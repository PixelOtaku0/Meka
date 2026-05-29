#include <ContentBrowserPanel.hpp>
#include <Editor.hpp>
#include <imgui.h>

#include <filesystem>

namespace MK {

	ContentBrowserPanel::ContentBrowserPanel(EditorContext* context) : EditorPanel(context) {}

	// a map of extension to index
	static std::unordered_map<str, u32> extensionToIndex = {

	};

	void ContentBrowserPanel::draw() {
		if (ImGui::Begin("Content Browser")) {

			// update state.
			if (ImGui::IsWindowHovered()) m_context->focused = Panel::ContentBrowser;

			// button to move up a directory.
			if (m_currentDir != m_assetsDir) {
				if (ImGui::Button("^")) {
					m_currentDir = m_currentDir.parent_path();
				}
				ImGui::SameLine();
			}
			ImGui::Text("current directory: %s", m_currentDir.string().c_str());
			ImGui::Separator();

			// go through all the filenames and directories.
			for (auto& entry : std::filesystem::directory_iterator(m_currentDir)) {

				str absolute_path = std::filesystem::absolute(entry).string();
				str relative_path = entry.path().string();
				str name = entry.path().filename().string();
				str extension = (entry.path().has_extension()) ? entry.path().extension().string() : "none";

				bool isDir = entry.is_directory();
				u64 filesize = isDir ? 0 : std::filesystem::file_size(entry);

				if (ImGui::Button(name.c_str())) {
					if (isDir) {
						m_currentDir /= entry.path().filename();
					}
					else {

					}
				}

				// tool tip with more information about the file.
				if (ImGui::BeginItemTooltip()) {
					ImGui::Text("absolute path: %s\nrelative path: %s\nextension: %s", absolute_path.c_str(), relative_path.c_str(), extension.c_str());
					ImGui::EndTooltip();
				}

			}

		}
		ImGui::End();
	}

} // MK