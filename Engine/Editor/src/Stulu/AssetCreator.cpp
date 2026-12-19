#include "AssetCreator.h"

#include "Stulu/App.h"

using namespace Stulu;

namespace Editor {
	ManagedAssetCreator::ManagedAssetCreator(const std::string& name, const std::string& extension, Mono::Class creatorClass,
		Mono::Method createMethod, const Ref<ScriptAssembly>& assembly)
		: AssetCreator(name, extension), m_object(createRef<MonoObjectInstance>(creatorClass, assembly.get())), m_createMethod(createMethod) {}

	bool ManagedAssetCreator::Create(const std::filesystem::path& path) const {
		Mono::String managedPath = Mono::String::New(App::get().getAssemblyManager()->getCoreDomain(), path.u8string());
		void* args[1] = { (MonoString*)managedPath };
		// exceptions are logged by the assembly, a missing file is the only result we can check
		m_object->CallMethod(m_createMethod, args);
		return std::filesystem::exists(path);
	}

	std::vector<Ref<AssetCreator>> ManagedAssetCreator::LoadFromAssembly(const Ref<ScriptAssembly>& assembly) {
		auto& scriptCore = App::get().getAssemblyManager()->getScriptCoreAssembly();
		Mono::Class creatorClass = scriptCore->CreateClass("Editor", "AssetCreator");
		Mono::Class attribute = scriptCore->CreateClass("Editor", "AssetCreatorAttribute");
		Mono::Method createMethod = creatorClass.GetMethodFromName("Impl_Create", 1);
		Mono::ClassField nameField = attribute.GetFieldFromName("name");
		Mono::ClassField extensionField = attribute.GetFieldFromName("extension");

		CORE_ASSERT(createMethod, "Method 'Impl_Create' not found!");
		CORE_ASSERT(nameField, "Field 'name' not found!");
		CORE_ASSERT(extensionField, "Field 'extension' not found!");

		std::vector<Ref<AssetCreator>> creators;
		for (Mono::Class& managedClass : assembly->LoadAllClasses(creatorClass)) {
			Mono::CustomAttrInfo attributeInfo = Mono::CustomAttrInfo::FromClass(managedClass);
			if (attributeInfo.HasAttribute(attribute)) {
				if (Mono::Object attributeObject = attributeInfo.GetAttribute(attribute)) {
					Mono::String name = nullptr, extension = nullptr;
					nameField.GetValue(attributeObject, &name);
					extensionField.GetValue(attributeObject, &extension);
					creators.push_back(createRef<ManagedAssetCreator>(name.ToUtf8(), extension ? extension.ToUtf8() : "", managedClass, createMethod, assembly));
				}
			}
			attributeInfo.Free();
		}
		return creators;
	}
}
