#pragma once
#include <Stulu/Resources/AssetsManager.h>

#include "Stulu/AssetCreator.h"
#include "Stulu/Panel.h"
#include "Stulu/Previewing.h"

namespace Editor {
	enum class FileInteractAction {
		None = 0,
		LeftClick = 1,
		RightClick = 2,
		DoubleClicked = 3,

		Pressed = LeftClick,
		Open = DoubleClicked,
	};


	class AssetBrowser : public Panel {
	public:
		AssetBrowser(const std::filesystem::path& path);
		virtual ~AssetBrowser() = default;

		virtual void DrawImGui() override;
		virtual void DrawImGuizmo() override {}
		virtual void PreWindow() override;
		virtual void PostWindow() override;
		virtual void Update() override;

		// for files
		void SetSelcted(const std::filesystem::path& path);
		// for files
		inline bool IsSelected(const std::filesystem::path& path) const {
			return m_selected == path;
		}
		// for files
		inline void ClearSelected() {
			m_selected = "";
		}
		inline auto GetSelcted() {
			return m_selected;
		}

		// for the selected directory
		inline bool IsSelectedPath(const std::filesystem::path& path) const {
			return m_path == path;
		}
		// for the selected directory
		inline void SetPath(const std::filesystem::path& path) {
			m_path = path;
		}

		inline auto& GetPreview() {
			return m_preview;
		}

		// Lets go of an asset before it is removed, so it does not stay loaded as a memory asset
		void ReleaseAsset(Stulu::UUID uuid);
		// The shown folder or the selected file may have been removed
		void OnFilesChanged();
		// Managed creators hold objects of the loaded app domain
		void LoadCreators();
		inline void ClearCreators() { m_creators.clear(); }
	private:
		const std::filesystem::path m_root;
		std::filesystem::path m_path;
		std::filesystem::path m_selected = "";
		
		Preview m_preview;
		
		std::vector<Stulu::Ref<AssetCreator>> m_creators;
		std::string m_search;
		std::filesystem::path m_selectedPopupFile;
		// deleted in Update, the current frame still draws the textures
		std::filesystem::path m_pendingDelete;

		float m_rounding = 4.0f;
		ImVec2 m_indent = { 6.0f, 7.0f };
		float m_iconSize = 100.0f;

		void DrawBrowser();
		void DrawDirectoryBrowser(const std::filesystem::path& path);
		void DrawFileContextMenu();
		void OpenCreateModal(const Stulu::Ref<AssetCreator>& creator);
		void OpenRenameModal(const std::filesystem::path& path);
		void OpenDeleteModal(const std::filesystem::path& path);
		// returns true when double pressed
		FileInteractAction DrawFileFrame(const std::filesystem::path& path, Stulu::SharedAssetData* asset, bool selected = false);

		void DeletePath(const std::filesystem::path& path);
		// works for files and directories
		bool MovePath(const std::filesystem::path& from, const std::filesystem::path& to);
		bool DirectoryContainsSub(const std::filesystem::path& path, bool onlyDirs = false);

		bool MoveAsset(const std::filesystem::path& targetDir, Stulu::UUID& receivedUUID);

		Stulu::Texture2D* GetIcon(Stulu::SharedAssetData* asset, const std::string& extension);
	};
}