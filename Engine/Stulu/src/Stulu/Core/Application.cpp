#include "st_pch.h"
#include "Application.h"

#include "Stulu/Input/Input.h"
#include "Stulu/Core/Platform.h"
#include "Stulu/Resources/Resources.h"
#include "Stulu/Types/Timestep.h"
#include "Stulu/ImGui/Gizmo.h"
#include "Stulu/Renderer/Renderer.h"
#include "Stulu/Renderer/Renderer2D.h"
#include "Stulu/Resources/AssetsManager.h"
#include "Stulu/Scripting/Managed/AssemblyManager.h"

#include "Stulu/Resources/AssetHandel.h"
#include "Stulu/Scripting/Managed/Bindings/Core/Asset.h"

namespace Stulu {
	extern "C" {
		_declspec(dllexport) DWORD NvOptimusEnablement = 1;
		_declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
	}

#define BIND_EVENT_FN(x) std::bind(&Application::x, this, std::placeholders::_1)
	
	
	Application* Application::s_instance = nullptr;

	Application::Application(const ApplicationInfo& appInfo)
		:m_appInfo(appInfo) {
		s_instance = this;
		m_cpuDispatcher = createScope<CpuDispatcher>(appInfo.threadPoolSize);
		m_assetsManager = createScope<AssetsManager>();

		Resources::EngineDataDir = appInfo.DataPath;
		Resources::AppDataDir = appInfo.AppPath;
		Resources::AppAssetDir = appInfo.AppAssetPath;

		Renderer::s_data.api = appInfo.api;

		Module::LoadBaseModules();
		if (!appInfo.AppNativeAssembly.empty())
			LoadNativeAssembly(appInfo.AppNativeAssembly);

		m_window = Window::create(m_appInfo.WindowProps);
		m_window->setEventCallback(BIND_EVENT_FN(onEvent));

		RenderCommand::init();

		if (appInfo.HideWindowOnSart) {
			m_window->hide();
		}

		if (appInfo.LoadDefaultAssets) {
			Renderer::init();
			CORE_INFO("Loading all Engine assets: {0}", appInfo.DataPath);
			Resources::load();
		}
		LoadingScreen(0.25f);

		if(!appInfo.AppManagedAssembly.empty())
			m_assembly = createRef<AssemblyManager>(appInfo.AppManagedAssembly, Resources::EngineDataDir + "/Stulu/Managed/Stulu.ScriptCore.dll", appInfo.DebugFeatures);

		Component::RegisterBaseComponents();


		// transfer ownership to layerstack, and attach modules to application
		for (size_t i = 0; i < m_moduleLoader.GetSize(); i++) {
			if (i >= m_moduleLoader.GetInsertIndex()) {
				pushOverlay((Layer*)m_moduleLoader[i]);
			}
			else {
				pushLayer((Layer*)m_moduleLoader[i]);
			}
		}
		LoadingScreen(0.5f);


		m_moduleLoader.clear();

		if (m_appInfo.EnableImgui) {
			m_imguiLayer = new ImGuiLayer();
			pushOverlay(m_imguiLayer);
		}

		LoadingScreen(0.75f);

		if (appInfo.LoadDefaultAssets) {
			Gizmo::init();
		}
		LoadingScreen(1.0f);
	}

	Application::~Application() {
		Gizmo::ShutDown();
		Resources::ReleaseAll();
		Renderer::Shutdown();

		// layerstack also contains modules
		m_layerStack.clear();

		if(m_assembly)
			StuluBindings::AssetHandle::CleanUpAssets(true);

		m_assetsManager.reset();

		Component::ClearRegisteredComponents();
		EventCaller::ClearRegisteredLayers();

		m_window.reset();
		m_assembly.reset();

		m_cpuDispatcher.reset();

		s_instance = nullptr;
	}

	void Application::LoadNativeAssembly(const std::string& path) {
		CORE_INFO("Loading native assembly: {0}", path);

		void* library = Platform::loadLibrary(path);
		if (!library)
			return;

		const auto createModule = (Module* (*)())Platform::getLibraryFunction(library, "StuluCreateModule");
		if (!createModule) {
			CORE_ERROR("Native assembly has no module, use ST_EXPORT_MODULE to export one: {0}", path);
			return;
		}

		Module* module = createModule();
		if (!module->onLoad(m_appInfo)) {
			CORE_ERROR("Native module {0} failed to load", module->GetPath());
			delete module;
			return;
		}
		m_moduleLoader.pushOverlay(module);
	}

	void Application::onEvent(Event& e) {
		ST_PROFILING_SCOPE("Application - Events");

		EventDispatcher dispacther(e);
		dispacther.dispatch<WindowCloseEvent>(BIND_EVENT_FN(onWindowClose));
		dispacther.dispatch<WindowResizeEvent>(BIND_EVENT_FN(onWindowResize));

		Input::onEvent(e);

		for (auto it = m_layerStack.end(); it != m_layerStack.begin();) {
			if (e.handled)
				break;
			(*--it)->onEvent(e);
		}

	}

	void Application::run() {
		m_lastFrameTime = Platform::getTime();
		m_runnig = true;
		while (m_runnig) {
			ST_PROFILING_SCOPE("Application - Loop");

			{
				ST_PROFILING_SCOPE("Application - System Events");
				Input::update();
				m_window->onUpdate();
			}

			float delta = ComputeTimings();

			m_window->getContext()->beginBuffer();

			if (!m_minimized) {
				ST_PROFILING_RENDERDATA_BEGIN();
				{
					ST_PROFILING_SCOPE("Application - Layer Updates");

					// update every layer
					for (const auto& layer : m_layerStack) {
						layer->onUpdate(delta);
					}
				}

				if (m_appInfo.EnableImgui) {
					// update imgui
					ST_PROFILING_SCOPE("Application - ImGui Updates");
					m_imguiLayer->Begin();
					{
						ST_PROFILING_SCOPE("ImGui - Layer Updates");

						for (const auto& layer : m_layerStack) {
							layer->onImguiRender(delta);
						}

						if (Gizmo::Begin()) {
							for (const auto& layer : m_layerStack) {
								layer->onRenderGizmo();
							}
						}
						Gizmo::End();
					}
					m_imguiLayer->End();
				}
				ST_PROFILING_RENDERDATA_END();
			}

			ST_PROFILING_SCOPE("Application - Swap Buffers");
			m_window->getContext()->swapBuffers();
		}
	}
	void Application::exit(int32_t code) {
		if (s_instance == nullptr) {
			CORE_CRITICAL("Application can't shut down! It hasn't been created yet");
			return;
		}
		if (s_instance->m_runnig == false) {
			CORE_WARN("Shutting down while loading!");
			CORE_INFO("Force Exit: {0}", code);
			::exit(code);
			return;
		}
		s_instance->m_runnig = false;
		CORE_INFO("Force Exit: {0}", code);
		return;
	}
	bool Application::onWindowClose(WindowCloseEvent& e) {
		exit(0);
		return m_runnig;
	}
	bool Application::onWindowResize(WindowResizeEvent& e) {
		m_minimized = e.getWidth() == 0 || e.getHeight() == 0;
		m_minimized ? 0 : Renderer::onWindowResize(e);
		return m_minimized;
	}
	Timestep Application::ComputeTimings()
	{
		Time::applicationRuntime = Platform::getTime();
		Timestep delta = Time::applicationRuntime - m_lastFrameTime;
		Time::frameTime = delta;
		Time::deltaTime = delta * Time::Scale;
		m_lastFrameTime = Time::applicationRuntime;
		return delta;
	}
	std::string Application::getWorkingDirectory() const {
		return CleanPath(Platform::getCurrentWorkingDirectory());
	}
	void Application::LoadingScreen(float progress) {
		const auto& app = s_instance;

		if (app->getApplicationInfo().HideWindowOnSart || !app->getApplicationInfo().LoadDefaultAssets)
			return;

		app->getWindow().getContext()->beginBuffer();

		//Load Texture for loading
		Renderer::onWindowResize(WindowResizeEvent(app->getWidth(), app->getHeight()));

		const float zoom = 0.75f;
		const float aspectRatio = (float)app->getWidth() / (float)app->getHeight();
		const glm::mat4 proj = glm::ortho(zoom * -aspectRatio, zoom * aspectRatio, zoom * -1.0f, zoom * 1.0f, .001f, 100.0f);
		const glm::mat4 view = glm::inverse(Math::createMat4(glm::vec3(.0f, .0f, .1f), glm::quat(glm::vec3(.0f)), glm::vec3(1.0f)));

		RenderCommand::setClearColor({ 0,0,0,1 });
		RenderCommand::clear();

		Renderer::uploadCameraBufferData(proj, view, glm::vec3(.0f, .0f, .1f), glm::vec3(.0f));
		Renderer2D::begin();
		Renderer2D::drawTexturedQuad(Math::createMat4(glm::vec3(.0f, .1f, .0f), glm::vec3(.75f)), Resources::LoadingTexture());
		Renderer2D::drawSlider(glm::vec3(.0f, -.3f, .0f), glm::vec3(1.f, .1f, 1.0f), progress);
		Renderer2D::flush();


		app->getWindow().onUpdate();
		app->getWindow().getContext()->swapBuffers();
	}

	const Ref<ScriptAssembly>& Application::getScriptCoreAssembly() const {
		return m_assembly->getScriptCoreAssembly();
	}
}