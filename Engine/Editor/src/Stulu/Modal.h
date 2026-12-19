#pragma once
#include <functional>
#include <string>

namespace Editor {
	// A blocking dialog. MainLayer::OpenModal shows it outside of the panel windows,
	// so the popup id does not depend on the window that opened it.
	class Modal {
	public:
		Modal(const std::string& title)
			: m_title(title) {}
		virtual ~Modal() = default;

		// Returns false once the dialog is finished
		virtual bool DrawContent() = 0;

		inline const std::string& GetTitle() const { return m_title; }
	private:
		std::string m_title;
	};

	class ConfirmModal : public Modal {
	public:
		ConfirmModal(const std::string& title, const std::string& message, const std::string& confirmLabel,
			std::function<void()> onConfirm, const std::string& detail = "");

		virtual bool DrawContent() override;
	private:
		std::string m_message;
		std::string m_detail;
		std::string m_confirmLabel;
		std::function<void()> m_onConfirm;
	};

	class NameInputModal : public Modal {
	public:
		// Returns why a name can not be used, or nullptr
		using Validator = std::function<const char*(const std::string& name)>;

		// The suffix is shown behind the input, but is not part of the name
		NameInputModal(const std::string& title, const std::string& message, const std::string& name, const std::string& suffix,
			const std::string& confirmLabel, Validator validate, std::function<void(const std::string& name)> onConfirm);

		virtual bool DrawContent() override;
	private:
		std::string m_message;
		std::string m_name;
		std::string m_suffix;
		std::string m_confirmLabel;
		Validator m_validate;
		std::function<void(const std::string&)> m_onConfirm;
	};
}
