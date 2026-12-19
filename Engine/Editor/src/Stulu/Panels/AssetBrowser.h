#pragma once
#include <Stulu/Resources/AssetsManager.h>

#include "Stulu/Panel.h"
#include "Stulu/Previewing.h"

namespace Editor {

	struct CreateFileOption {
		std::string Name;
		std::string Extension;
		std::function<bool(const std::filesystem::path&)> Create;
	};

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
	private:
		const std::filesystem::path m_root;
		std::filesystem::path m_path;
		std::filesystem::path m_selected = "";
		
		Preview m_preview;
		
		const std::vector<CreateFileOption> m_createFileOptions;
		const CreateFileOption* m_currentCreateOption = nullptr;
		// text of the create and rename popups, without the extension
		std::string m_assetNameInput;
		std::string m_search;
		std::filesystem::path m_selectedPopupFile;
		// opened by DrawPopUps, because the id of a popup depends on the window that opens it
		const char* m_requestedPopup = nullptr;
		// deleted in Update, the current frame still draws the textures
		std::filesystem::path m_pendingDelete;

		float m_rounding = 4.0f;
		ImVec2 m_indent = { 6.0f, 7.0f };
		float m_iconSize = 100.0f;

		void DrawBrowser();
		void DrawDirectoryBrowser(const std::filesystem::path& path);
		void DrawFileContextMenu();
		void DrawPopUps();
		void DrawCreateModal();
		void DrawRenameModal();
		void DrawDeleteModal();
		// draws the name input and the buttons, returns true when a valid name was confirmed
		bool DrawNameInput(const char* confirmLabel, const std::filesystem::path& folder, const std::string& extension,
			const std::filesystem::path& currentPath = {});
		// returns true when double pressed
		FileInteractAction DrawFileFrame(const std::filesystem::path& path, bool selected = false);

		void DeletePath(const std::filesystem::path& path);
		// works for files and directories
		bool MovePath(const std::filesystem::path& from, const std::filesystem::path& to);
		bool DirectoryContainsSub(const std::filesystem::path& path, bool onlyDirs = false);

		bool MoveAsset(const std::filesystem::path& targetDir, Stulu::UUID& receivedUUID);

		Stulu::Texture2D* GetIcon(Stulu::SharedAssetData* asset, const std::string& extension);
	};
}