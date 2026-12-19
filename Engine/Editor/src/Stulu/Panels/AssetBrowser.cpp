#include "AssetBrowser.h"

#include "Stulu/Style.h"
#include "Stulu/Controls.h"
#include "Stulu/MainLayer.h"
#include "Stulu/Notification.h"
#include <Stulu/Resources.h>
#include <Stulu/Resources/Resources.h>
#include <Stulu/Resources/AssetsManager.h>
#include <magic_enum/magic_enum.hpp>

using namespace Stulu;

namespace Editor {
	static constexpr const char* CreatePopup = "Create Asset";
	static constexpr const char* RenamePopup = "Rename Asset";
	static constexpr const char* DeletePopup = "Delete Asset";

	static bool CreateDirectoryAsset(const std::filesystem::path& path) {
		std::error_code error;
		return std::filesystem::create_directory(path, error);
	}
	static bool CreateMaterialAsset(const std::filesystem::path& path) {
		SharedMaterialAssetData material(Stulu::UUID(), path.string());
		material.SetMaterial(Stulu::Resources::CreateMaterial(path.stem().string()));
		return material.Save();
	}
	static bool CreateSceneAsset(const std::filesystem::path& path) {
		Scene scene;
		SceneSerializer(&scene).Serialze(path.string());
		return std::filesystem::exists(path);
	}
	static bool CreateScriptAsset(const std::filesystem::path& path) {
		std::string className = path.stem().u8string();
		std::replace_if(className.begin(), className.end(), [](unsigned char c) { return c >= 128 || !std::isalnum(c); }, '_');
		if (std::isdigit((unsigned char)className[0]))
			className.insert(0, 1, '_');

		std::ofstream stream(path);
		stream << "using Stulu;\n\n"
			<< "public class " << className << " : Component {\n"
			<< "\tpublic override void onStart() {\n\t}\n\n"
			<< "\tpublic override void onUpdate() {\n\t}\n"
			<< "}\n";
		stream.close();
		if (!stream)
			return false;

		ImGui::InsertNotification({ ImGuiToastType::Info, "Scripts are compiled when the editor starts" });
		return true;
	}

	// Returns the reason why the name can not be used, or nullptr
	static const char* FindNameProblem(const std::string& name) {
		if (name.empty())
			return "Enter a name";
		if (name.find_first_of("<>:\"/\\|?*") != std::string::npos)
			return "A name can not contain < > : \" / \\ | ? *";
		if (name.back() == '.' || name.back() == ' ')
			return "A name can not end with a dot or a space";
		// the browser hides these files
		if (std::filesystem::u8path(name).extension() == ".meta")
			return "A name can not end with .meta";
		try {
			// paths are passed on as narrow strings, which throws for characters outside of the system code page
			(void)std::filesystem::u8path(name).string();
		}
		catch (const std::system_error&) {
			return "The name contains unsupported characters";
		}
		return nullptr;
	}

	static bool IsSameFile(const std::filesystem::path& a, const std::filesystem::path& b) {
		std::error_code error;
		return std::filesystem::equivalent(a, b, error);
	}

	static std::filesystem::path GetMetaPath(const std::filesystem::path& path) {
		std::filesystem::path meta = path;
		meta += ".meta";
		return meta;
	}

	// All registered assets of a file or a directory
	static std::vector<std::pair<Stulu::UUID, std::filesystem::path>> CollectAssets(const std::filesystem::path& path) {
		std::vector<std::pair<Stulu::UUID, std::filesystem::path>> assets;
		const auto collect = [&](const std::filesystem::path& file) {
			if (file.extension() == ".meta")
				return;
			if (const SharedAssetData* asset = AssetsManager::GlobalInstance().GetFromPath(file.string()))
				assets.push_back({ asset->GetUUID(), file });
		};

		if (std::filesystem::is_directory(path)) {
			for (const auto& entry : std::filesystem::recursive_directory_iterator(path)) {
				if (!entry.is_directory())
					collect(entry.path());
			}
		}
		else {
			collect(path);
		}
		return assets;
	}

	static void ReportError(const std::string& message) {
		ST_ERROR("{0}", message);
		ImGui::InsertNotification({ ImGuiToastType::Error, "%s", message.c_str() });
	}

	AssetBrowser::AssetBrowser(const std::filesystem::path& path)
		: m_path(path), m_root(path), Panel("Assets"), m_createFileOptions({
			{ "Folder", "", CreateDirectoryAsset },
			{ "Material", ".smaterial", CreateMaterialAsset },
			{ "Scene", ".scene", CreateSceneAsset },
			{ "C# Script", ".cs", CreateScriptAsset },
		}) {}

	void AssetBrowser::DrawImGui() {
		ST_PROFILING_SCOPE("ImGui - Asset Browser");

		const float minPanelSize = 100.0f;

		if (ImGui::BeginChild("DirectoryBrowser", ImVec2(minPanelSize, 0), ImGuiChildFlags_ResizeX | ImGuiChildFlags_Borders)) {
			ImGui::SetCursorPosY(ImGui::GetCursorPosY() + m_indent.y);
			ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 1.0f);
			DrawDirectoryBrowser(m_root);
			ImGui::PopStyleVar();
		}
		ImGui::EndChild();

		ImGui::SameLine(0.0f, 0.0f);

		if (ImGui::BeginChild("FileBrowser", ImVec2(0, 0), ImGuiChildFlags_Borders)) {
			ImGui::Indent(m_indent.x);
			ImGui::SetCursorPosY(ImGui::GetCursorPosY() + m_indent.y);
			DrawBrowser();
		}
		ImGui::EndChild();

		DrawPopUps();
	}
	void AssetBrowser::PreWindow() {
		m_indent = ImGui::GetStyle().WindowPadding;
		m_rounding = ImGui::GetStyle().ChildRounding;

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
		ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0.0f);
	}

	void AssetBrowser::PostWindow() {
		ImGui::PopStyleVar(2);
	}

	void AssetBrowser::Update() {
		if (m_pendingDelete.empty())
			return;

		DeletePath(m_pendingDelete);
		m_pendingDelete.clear();
	}

	void AssetBrowser::SetSelcted(const std::filesystem::path& path) {
		m_selected = path;

		auto& editor = App::get().GetLayer().GetPanel<AssetEditor>();
		const auto* assetData = AssetsManager::GlobalInstance().GetFromPath(path.string());
		if (assetData) {
			editor.SetAsset(assetData->GetUUID());
		}

	}

	void AssetBrowser::DrawBrowser() {
		// top bar
		{
			const bool disabled = IsSelectedPath(m_root);
			if (disabled)
				ImGui::BeginDisabled();
			if (ImGui::Button(ICON_FK_BACKWARD)) {
				m_path = m_path.parent_path();
			}

			if (!disabled) {
				Stulu::UUID receivedUUID = Controls::ReceiveDragDopAsset("", true);
				if (receivedUUID != Stulu::UUID::null) {
					MoveAsset(m_path.parent_path(), receivedUUID);
				}
				else if (Controls::DragDropHoverBtnPressed()) {
					m_path = m_path.parent_path();
				}
			}

			if (disabled)
				ImGui::EndDisabled();

			ImGui::SameLine();
			const float targetWidth = ImGui::GetContentRegionAvail().x / 4.0f;
			ImGui::SetNextItemWidth(glm::min(glm::max(targetWidth, 200.0f), 300.0f));
			ImGui::InputTextWithHint("##SearchBar", ICON_FK_SEARCH " Search...", &m_search);

			ImGui::SameLine();

			std::string relPath = std::filesystem::relative(m_path, m_root).string();
			std::replace(relPath.begin(), relPath.end(), '\\', '/');
			
			ImGui::PushFontLarge();

			float yPos = ImGui::GetCursorPosY() - ImGui::GetStyle().FramePadding.y;

			size_t pos = 0;
			while (pos < relPath.size()) {
				size_t location = relPath.find('/', pos);

				if (location == std::string::npos)
					location = relPath.size();

				if (pos != 0) {
					ImGui::SameLine();
					ImGui::SetCursorPosY(yPos);
					ImGui::TextDisabled("/");

					ImGui::SameLine();
				}
				ImGui::SetCursorPosY(yPos);
				ImGui::TextDisabled("%s", relPath.substr(pos, location - pos).c_str());

				pos = location + 1;
			}
			ImGui::PopFont();
		}
		ImGui::Separator();

		float frameSize = m_iconSize + (ImGui::GetStyle().ItemSpacing.x * 2.0f);
		float width = ImGui::GetContentRegionAvail().x;
		int frameCount = std::max((int)(width / frameSize), 1);
		ImGui::BeginColumns("AssetBrowserCols", frameCount, ImGuiOldColumnFlags_NoBorder | ImGuiOldColumnFlags_NoResize);

		bool openFileMenu = false;
		for (auto& directory : std::filesystem::directory_iterator(m_path)) {
			const auto& path = directory.path();
			if (path.extension() == ".meta")
				continue;
			// when files get deleted inside this loop, they are still persisten inside the iterator
			if (!std::filesystem::exists(path))
				continue;

			FileInteractAction action = DrawFileFrame(path, IsSelected(path));

			if(action == FileInteractAction::Pressed) {
				SetSelcted(path);
			}
			if (action == FileInteractAction::Open && directory.is_directory()) {
				SetPath(path);
			}
			if (action == FileInteractAction::RightClick) {
				m_selectedPopupFile = path;
				openFileMenu = true;
			}

			ImGui::NextColumn();
		}
		ImGui::EndColumns();

		if (openFileMenu)
			ImGui::OpenPopup("SELECTED_ASSET_CONTEXT_MENU");
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, m_indent);
		DrawFileContextMenu();
		ImGui::PopStyleVar();
	}
	void AssetBrowser::DrawDirectoryBrowser(const std::filesystem::path& path) {
		for (auto& entry : std::filesystem::directory_iterator(path)) {
			if (!entry.is_directory())
				continue;
			const auto& entryPath = entry.path();
			const bool hasChilds = DirectoryContainsSub(entryPath, true);
			const std::string fileName = entry.path().filename().u8string();
			const std::string idString = entry.path().string();
			const ImGuiID treeID = ImGui::GetCurrentWindow()->GetID(idString.c_str());

			ImGuiTreeNodeFlags treeFlags =
				ImGuiTreeNodeFlags_SpanFullWidth |
				ImGuiTreeNodeFlags_FramePadding |
				ImGuiTreeNodeFlags_OpenOnArrow;
			if (!hasChilds)
				treeFlags |= ImGuiTreeNodeFlags_Leaf;


			std::stringstream display;

			if (IsSelectedPath(entryPath)) {
				treeFlags |= ImGuiTreeNodeFlags_Selected;
			}
			if (ImGui::TreeNodeGetOpen(treeID)) {
				display << ICON_FK_FOLDER_OPEN;
			}
			else {
				display << ICON_FK_FOLDER;
			}
			display << ' ' << fileName;
			
			bool open = ImGui::TreeNodeEx(idString.c_str(), treeFlags, "%s", display.str().c_str());

			if (ImGui::IsItemClicked()) {
				SetPath(entryPath);
			}

			Stulu::UUID receivedUUID = Controls::ReceiveDragDopAsset("", true);
			if (receivedUUID != Stulu::UUID::null) {
				MoveAsset(entry.path(), receivedUUID);
			}
			else if (Controls::DragDropHoverBtnPressed()) {
				SetPath(entryPath);
			}

			if (open) {
				if (hasChilds) {
					DrawDirectoryBrowser(entryPath);
				}

				ImGui::TreePop();
			}
		}
	}

	void AssetBrowser::DrawFileContextMenu() {
		if (ImGui::BeginPopup("SELECTED_ASSET_CONTEXT_MENU")) {
			if (ImGui::MenuItem("Rename")) {
				const bool isDirectory = std::filesystem::is_directory(m_selectedPopupFile);
				m_assetNameInput = (isDirectory ? m_selectedPopupFile.filename() : m_selectedPopupFile.stem()).u8string();
				m_requestedPopup = RenamePopup;
			}
			if (ImGui::MenuItem("Delete")) {
				m_requestedPopup = DeletePopup;
			}
			ImGui::EndPopup();
		}

		if (ImGui::BeginPopupContextWindow("NO_ASSET_CONTEXT_MENU", ImGuiPopupFlags_MouseButtonRight | ImGuiPopupFlags_NoOpenOverItems)) {
			if (ImGui::BeginMenu("Create")) {
				for (const CreateFileOption& option : m_createFileOptions) {
					if (ImGui::MenuItem(option.Name.c_str())) {
						m_currentCreateOption = &option;
						m_assetNameInput = "New " + option.Name;
						m_requestedPopup = CreatePopup;
					}
				}
				ImGui::EndMenu();
			}
			ImGui::EndPopup();
		}
	}

	void AssetBrowser::DrawPopUps() {
		if (m_requestedPopup) {
			ImGui::OpenPopup(m_requestedPopup);
			m_requestedPopup = nullptr;
		}

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, m_indent);
		DrawCreateModal();
		DrawRenameModal();
		DrawDeleteModal();
		ImGui::PopStyleVar();
	}

	bool AssetBrowser::DrawNameInput(const char* confirmLabel, const std::filesystem::path& folder, const std::string& extension,
		const std::filesystem::path& currentPath) {
		if (ImGui::IsWindowAppearing())
			ImGui::SetKeyboardFocusHere();
		bool confirmed = ImGui::InputText("##NAME_INPUT", &m_assetNameInput, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll);
		if (!extension.empty()) {
			ImGui::SameLine();
			ImGui::TextDisabled("%s", extension.c_str());
		}

		const char* problem = FindNameProblem(m_assetNameInput);
		if (!problem) {
			const auto target = folder / std::filesystem::u8path(m_assetNameInput + extension);
			// changing the case of a name finds the file itself
			if (std::filesystem::exists(target) && (currentPath.empty() || !IsSameFile(target, currentPath)))
				problem = "This name is already used";
		}
		ImGui::TextDisabled("%s", problem ? problem : "");

		if (ImGui::Button("Cancel"))
			ImGui::CloseCurrentPopup();
		ImGui::SameLine();
		ImGui::BeginDisabled(problem != nullptr);
		confirmed |= ImGui::Button(confirmLabel);
		ImGui::EndDisabled();

		return confirmed && !problem;
	}

	void AssetBrowser::DrawCreateModal() {
		if (!ImGui::BeginPopupModal(CreatePopup, 0, ImGuiWindowFlags_AlwaysAutoResize))
			return;

		ImGui::Text("Create %s", m_currentCreateOption->Name.c_str());
		if (DrawNameInput("Create", m_path, m_currentCreateOption->Extension)) {
			const auto path = m_path / std::filesystem::u8path(m_assetNameInput + m_currentCreateOption->Extension);
			if (!m_currentCreateOption->Create(path)) {
				ReportError("Could not create " + path.string());
			}
			else if (!std::filesystem::is_directory(path)) {
				AssetsManager::GlobalInstance().LoadFile(path.string());
				SetSelcted(path);
			}
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndPopup();
	}

	void AssetBrowser::DrawRenameModal() {
		if (!ImGui::BeginPopupModal(RenamePopup, 0, ImGuiWindowFlags_AlwaysAutoResize))
			return;

		const bool isDirectory = std::filesystem::is_directory(m_selectedPopupFile);
		const std::string extension = isDirectory ? "" : m_selectedPopupFile.extension().u8string();
		const auto folder = m_selectedPopupFile.parent_path();

		ImGui::Text("Rename %s", m_selectedPopupFile.filename().u8string().c_str());
		if (DrawNameInput("Rename", folder, extension, m_selectedPopupFile)) {
			MovePath(m_selectedPopupFile, folder / std::filesystem::u8path(m_assetNameInput + extension));
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndPopup();
	}

	void AssetBrowser::DrawDeleteModal() {
		if (!ImGui::BeginPopupModal(DeletePopup, 0, ImGuiWindowFlags_AlwaysAutoResize))
			return;

		const bool isDirectory = std::filesystem::is_directory(m_selectedPopupFile);
		ImGui::Text(isDirectory ? "Delete %s and everything inside?" : "Delete %s?", m_selectedPopupFile.filename().u8string().c_str());
		ImGui::Text("You will not be able to restore it!");
		ImGui::TextDisabled("Objects that use it keep the loaded data until the editor is closed.");

		if (ImGui::Button("Cancel"))
			ImGui::CloseCurrentPopup();
		ImGui::SameLine();
		if (ImGui::Button("Delete")) {
			m_pendingDelete = m_selectedPopupFile;
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndPopup();
	}
	static std::string AssetClassToDisplayString(const std::string& typeString) {
		return typeString.substr(0, typeString.find("Asset"));
	}

	FileInteractAction AssetBrowser::DrawFileFrame(const std::filesystem::path& path, bool selected) {
		const float descriptionHeight = m_iconSize / 2.0f;
		const ImVec2 iconSize(m_iconSize, m_iconSize);
		const ImVec2 descriptionSize(m_iconSize, descriptionHeight);
		const ImVec2 totalSize(m_iconSize, m_iconSize + descriptionHeight);

		const ImVec4 imageBgColor = ImGui::GetStyle().Colors[ImGuiCol_PopupBg];
		const ImVec4 descriptionBgColor = ImGui::GetStyle().Colors[ImGuiCol_FrameBg];
		const ImVec4 shadowsColor = ImGui::GetStyle().Colors[ImGuiCol_TitleBg];
			  ImVec4 tintColor = ImGui::GetStyle().Colors[ImGuiCol_Text];
		const ImVec2 padding = ImVec2(ImGui::GetStyle().FramePadding.x / 2.0f, ImGui::GetStyle().FramePadding.y);

		const bool isDirectory = std::filesystem::is_directory(path);
		const std::string fileName = path.stem().u8string();

		ImGui::PushID(path.string().c_str());

		const ImVec2 pos = ImGui::GetCursorPos();
		const ImVec2 screenPos = ImGui::GetCursorScreenPos();

		FileInteractAction action = FileInteractAction::None;

		if (ImGui::Selectable("##selector", selected, 0, totalSize)) {
			action = FileInteractAction::Pressed;
		}
		if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
			action = FileInteractAction::Open;
		}
		else if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) {
			action = FileInteractAction::RightClick;
		}
		SharedAssetData* asset = nullptr;

		// draggin
		if (std::filesystem::is_directory(path)) {
			Stulu::UUID receivedUUID = Controls::ReceiveDragDopAsset("", true);
			if (receivedUUID != Stulu::UUID::null) {
				MoveAsset(path, receivedUUID);
			}
			else if (Controls::DragDropHoverBtnPressed()) {
				action = FileInteractAction::Open;
			}
			// directory icon is colored
			tintColor = ImVec4(1, 1, 1, 1);
		}
		else {
			asset = AssetsManager::GlobalInstance().GetFromPath(path.string());
			if (!asset) {
				Stulu::UUID uuid = AssetsManager::GlobalInstance().LoadFile(path.string());
				asset = AssetsManager::GlobalInstance().GetRaw(uuid);
			}
			Controls::DragDropAsset(asset->GetUUID(), asset->GetTypeName());
		}

		// bg
		if (!isDirectory) {
			// shadows
			ImGui::GetWindowDrawList()->AddRectFilled(screenPos, screenPos + totalSize + ImVec2(1, 1), ImGui::GetColorU32(shadowsColor), m_rounding);
			// rect
			ImGui::GetWindowDrawList()->AddRectFilled(screenPos, screenPos + totalSize, ImGui::GetColorU32(descriptionBgColor), m_rounding);
			// image bg
			ImGui::GetWindowDrawList()->AddRectFilled(screenPos, screenPos + iconSize, ImGui::GetColorU32(imageBgColor), 0.0f);
		}

		// icon
		const ImVec2 offset = iconSize * (1.0f / 8.0f);
		const ImVec2 imageSize = iconSize - offset;

		ImGui::SetCursorPos(pos + (offset / 2.0f));
		Texture2D* icon = asset ? GetIcon(asset, path.extension().string()) : Resources::GetDirectoryIcon();
		ImGui::Image(icon, imageSize, { 0,1 }, { 1,0 }, tintColor, { 0,0,0,0 });
		
		// header
		ImVec2 namePos = pos + ImVec2(0.0f, iconSize.y) + ImVec2(padding.x, padding.y);
		ImGui::SetCursorPos(namePos);

		if (isDirectory) {
			// centerText
			const float availSpace = descriptionSize.x - 2.0f * padding.x;
			const float nameSize = ImGui::CalcTextSize(fileName.c_str(), 0, false, availSpace).x + 10.0f;
			const float text_indentation = ((availSpace - nameSize) * 0.5f);

			ImGui::SetCursorPosX(ImGui::GetCursorPosX() + text_indentation);
			ImGui::PushTextWrapPos(pos.x + descriptionSize.x - text_indentation);
		}
		else {
			ImGui::PushTextWrapPos(pos.x + descriptionSize.x);
		}

		ImGui::TextWrapped("%s", fileName.c_str());
		ImGui::PopTextWrapPos();


		// type
		if (!isDirectory) {
			ImGui::PushFontSmall();

			std::string tag = asset ? AssetClassToDisplayString(asset->GetTypeName()) : "Directory";
			std::transform(tag.begin(), tag.end(), tag.begin(), ::toupper);

			ImVec2 typeSize = ImGui::CalcTextSize(tag.c_str());
			ImGui::SetCursorPos(pos + totalSize - ImVec2(typeSize) - padding);
			ImGui::TextDisabled(tag.c_str());

			ImGui::PopFont();
		}
		ImGui::PopID();

		// dummy for adding item size to cursor pos and cursor_prev_line so SameLine will work again
		ImGui::SetCursorPos(pos);
		ImGui::Dummy(totalSize);

		return action;
	}

	void AssetBrowser::DeletePath(const std::filesystem::path& path) {
		const auto assets = CollectAssets(path);

		std::error_code error;
		std::filesystem::remove_all(path, error);
		if (error)
			ReportError("Could not delete " + path.string() + ": " + error.message());
		else
			std::filesystem::remove(GetMetaPath(path), error);

		auto& assetEditor = App::get().GetLayer().GetPanel<AssetEditor>();
		for (const auto& [uuid, file] : assets) {
			// a directory can be deleted partially
			if (std::filesystem::exists(file))
				continue;

			if (assetEditor.GetAsset() == uuid)
				assetEditor.SetAsset(Stulu::UUID::null);
			m_preview.Remove(uuid);
			AssetsManager::GlobalInstance().RemoveAsset(uuid);
		}
		if (!std::filesystem::exists(m_selected))
			ClearSelected();
	}

	bool AssetBrowser::DirectoryContainsSub(const std::filesystem::path& path, bool onlyDirs) {
		for (auto& entry : std::filesystem::directory_iterator(path)) {
			if (onlyDirs) {
				if (entry.is_directory())
					return true;
			}
			else {
				return true;
			}
		}
		return false;
	}

	bool AssetBrowser::MoveAsset(const std::filesystem::path& targetDir, Stulu::UUID& receivedUUID) {
		SharedAssetData* received = AssetsManager::GlobalInstance().GetRaw(receivedUUID);
		if (!received) return false;

		const std::filesystem::path path = received->GetPath();
		return MovePath(path, targetDir / path.filename());
	}

	bool AssetBrowser::MovePath(const std::filesystem::path& from, const std::filesystem::path& to) {
		if (!std::filesystem::exists(from)) {
			ReportError("Cannot find: " + from.string());
			return false;
		}
		const bool sameFile = IsSameFile(from, to);
		if (std::filesystem::exists(to) && !sameFile) {
			ReportError("Cannot override: " + to.string());
			return false;
		}

		const bool isDirectory = std::filesystem::is_directory(from);
		const auto oldMeta = GetMetaPath(from), newMeta = GetMetaPath(to);
		if (!isDirectory && std::filesystem::exists(newMeta) && !sameFile) {
			ReportError("Cannot override: " + newMeta.string());
			return false;
		}

		const auto assets = CollectAssets(from);
		const bool wasSelected = !m_selected.empty() && IsSameFile(m_selected, from);

		std::error_code error;
		std::filesystem::rename(from, to, error);
		if (!error && !isDirectory) {
			std::filesystem::rename(oldMeta, newMeta, error);
			if (error) {
				// without its meta file the asset would lose its id
				std::error_code rollbackError;
				std::filesystem::rename(to, from, rollbackError);
			}
		}
		if (error) {
			ReportError("Could not move " + from.string() + ": " + error.message());
			return false;
		}

		for (const auto& [uuid, file] : assets) {
			const auto target = isDirectory ? to / file.lexically_relative(from) : to;
			AssetsManager::GlobalInstance().UpdatePath(uuid, target.generic_string());
		}
		if (wasSelected)
			m_selected = to;

		App::get().GetLayer().OnAssetMoved(from, to);
		return true;
	}
	Stulu::Texture2D* AssetBrowser::GetIcon(Stulu::SharedAssetData* asset, const std::string& extension) {
		if (asset->GetTypeID() == Texture2DAsset::TypeID()) {
			Texture2DAsset texture = AssetsManager::GlobalInstance().GetAsset<Texture2DAsset>(asset->GetUUID());
			return m_preview.GetTexturePreview(texture).get();
		}
		if (asset->GetTypeID() == RenderTextureAsset::TypeID()) {
			RenderTextureAsset texture = AssetsManager::GlobalInstance().GetAsset<RenderTextureAsset>(asset->GetUUID());
			return m_preview.GetRenderTexturePreview(texture).get();
		}
		if (asset->GetTypeID() == SkyBoxAsset::TypeID()) {
			SkyBoxAsset texture = AssetsManager::GlobalInstance().GetAsset<SkyBoxAsset>(asset->GetUUID());
			return m_preview.GetSkyboxPreview(texture).get();
		}
		if (asset->GetTypeID() == MeshAsset::TypeID()) {
			MeshAsset meshAsset = AssetsManager::GlobalInstance().GetAsset<MeshAsset>(asset->GetUUID());
			return m_preview.GetMeshPreview(meshAsset).get();
		}
		if (asset->GetTypeID() == MaterialAsset::TypeID()) {
			MaterialAsset materialAsset = AssetsManager::GlobalInstance().GetAsset<MaterialAsset>(asset->GetUUID());
			return m_preview.GetMaterialPreview(materialAsset).get();
		}
		if (asset->GetTypeID() == SceneAsset::TypeID()) {
			return Resources::GetSceneIcon();
		}

		return Resources::GetCodeIcon(extension);
	}
}