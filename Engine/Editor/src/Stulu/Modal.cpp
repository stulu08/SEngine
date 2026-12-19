#include "Modal.h"

#include "Stulu/Style.h"

namespace Editor {
	ConfirmModal::ConfirmModal(const std::string& title, const std::string& message, const std::string& confirmLabel,
		std::function<void()> onConfirm, const std::string& detail)
		: Modal(title), m_message(message), m_detail(detail), m_confirmLabel(confirmLabel), m_onConfirm(std::move(onConfirm)) {}

	bool ConfirmModal::DrawContent() {
		ImGui::TextUnformatted(m_message.c_str());
		if (!m_detail.empty())
			ImGui::TextDisabled("%s", m_detail.c_str());

		if (ImGui::Button("Cancel"))
			return false;
		ImGui::SameLine();
		if (ImGui::Button(m_confirmLabel.c_str())) {
			m_onConfirm();
			return false;
		}
		return true;
	}

	NameInputModal::NameInputModal(const std::string& title, const std::string& message, const std::string& name, const std::string& suffix,
		const std::string& confirmLabel, Validator validate, std::function<void(const std::string& name)> onConfirm)
		: Modal(title), m_message(message), m_name(name), m_suffix(suffix), m_confirmLabel(confirmLabel),
		m_validate(std::move(validate)), m_onConfirm(std::move(onConfirm)) {}

	bool NameInputModal::DrawContent() {
		ImGui::TextUnformatted(m_message.c_str());

		if (ImGui::IsWindowAppearing())
			ImGui::SetKeyboardFocusHere();
		bool confirmed = ImGui::InputText("##NAME_INPUT", &m_name, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll);
		if (!m_suffix.empty()) {
			ImGui::SameLine();
			ImGui::TextDisabled("%s", m_suffix.c_str());
		}

		const char* problem = m_validate(m_name);
		ImGui::TextDisabled("%s", problem ? problem : "");

		if (ImGui::Button("Cancel"))
			return false;
		ImGui::SameLine();
		ImGui::BeginDisabled(problem != nullptr);
		confirmed |= ImGui::Button(m_confirmLabel.c_str());
		ImGui::EndDisabled();

		if (confirmed && !problem) {
			m_onConfirm(m_name);
			return false;
		}
		return true;
	}
}
