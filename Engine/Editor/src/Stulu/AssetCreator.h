#pragma once
#include <Stulu.h>
#include <Stulu/Scripting/Managed/MonoObjectInstance.h>

#include <filesystem>
#include <functional>
#include <string>
#include <vector>

namespace Editor {
	// An entry of the Create menu in the asset browser
	class AssetCreator {
	public:
		AssetCreator(const std::string& name, const std::string& extension)
			: m_name(name), m_extension(extension) {}
		virtual ~AssetCreator() = default;

		// Writes the new asset to path, which does not exist yet
		virtual bool Create(const std::filesystem::path& path) const = 0;

		inline const std::string& GetName() const { return m_name; }
		// Empty for directories
		inline const std::string& GetExtension() const { return m_extension; }
	private:
		std::string m_name;
		std::string m_extension;
	};

	class NativeAssetCreator : public AssetCreator {
	public:
		using CreateFn = std::function<bool(const std::filesystem::path&)>;

		NativeAssetCreator(const std::string& name, const std::string& extension, CreateFn create)
			: AssetCreator(name, extension), m_create(std::move(create)) {}

		virtual bool Create(const std::filesystem::path& path) const override { return m_create(path); }
	private:
		CreateFn m_create;
	};

	// A C# class that derives from Editor.AssetCreator and has the Editor.AssetCreatorAttribute
	class ManagedAssetCreator : public AssetCreator {
	public:
		ManagedAssetCreator(const std::string& name, const std::string& extension, Stulu::Mono::Class creatorClass,
			Stulu::Mono::Method createMethod, const Stulu::Ref<Stulu::ScriptAssembly>& assembly);

		virtual bool Create(const std::filesystem::path& path) const override;

		static std::vector<Stulu::Ref<AssetCreator>> LoadFromAssembly(const Stulu::Ref<Stulu::ScriptAssembly>& assembly);
	private:
		Stulu::Ref<Stulu::MonoObjectInstance> m_object;
		Stulu::Mono::Method m_createMethod;
	};
}
