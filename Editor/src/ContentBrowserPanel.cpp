#include <ContentBrowserPanel.hpp>
#include <Editor.hpp>
#include <imgui.h>
#include <IconsFontAwesome7.h>

namespace mk {

	ContentBrowserPanel::ContentBrowserPanel(EditorContext* context) : EditorPanel(context) {
		m_currentDir = ProjectManager::getProjectPath();
	}

	void ContentBrowserPanel::draw() {
		if (ImGui::Begin("Content Browser")) {

			// update state.
			if (ImGui::IsWindowHovered()) m_context->focused = Panel::ContentBrowser;

			// button to move up a directory.
			if (m_currentDir != ProjectManager::getProjectPath()) {
				if (ImGui::Button("^")) {
					m_currentDir = m_currentDir.parent_path();
				}
				ImGui::SameLine();
			}
			ImGui::Text("%s", m_currentDir.string().c_str());
			ImGui::Separator();

			// go through all the filenames and directories.
			for (auto& entry : std::filesystem::directory_iterator(m_currentDir)) {

				// extra information
				path absolute_path = std::filesystem::absolute(entry).lexically_normal();
				path relative_path = entry.path().lexically_normal();
				str name = entry.path().filename().string();
				str extension = (relative_path.has_extension()) ? relative_path.extension().string() : "none";
				bool isDir = entry.is_directory();

				u64 size = isDir ? 0 : std::filesystem::file_size(entry);

				// don't show the "metadata" files.
				if (extension == ".meta") continue;

				// get asset information
				AssetHandle handle = AssetManager::getHandle(relative_path);
				AssetView view = AssetManager::getView(handle);

				// figure out what the icon is
				str icon = ICON_FA_FOLDER;
				if (!isDir) {
					if (handle) {
						switch (view.metadata.type) {
						case AssetMetadata::AssetType::TEXTURE:
							icon = ICON_FA_IMAGE;
							break;
						case AssetMetadata::AssetType::FONT:
							icon = ICON_FA_FONT;
							break;
						case AssetMetadata::AssetType::MODEL:
							icon = ICON_FA_CUBES;
							break;
						default:
							icon = ICON_FA_FILE;
							break;
						}
					}
					else {
						icon = ICON_FA_FILE;
					}
				}

				// display the folders and files
				str iconAndName = icon + " " + name.c_str();
				str buttonId = "###" + iconAndName;
				const char* buttonLabel = buttonId.c_str();

				ImVec2 contentRegion = ImGui::GetContentRegionAvail();
				ImVec2 buttonSize = { contentRegion.x * 0.90f, 0.0f };

				if (isDir) {

					// draw button
					ImGui::PushStyleVar(ImGuiStyleVar_SeparatorTextAlign, ImVec2(0.0f, 0.5f));
					if (ImGui::Selectable(iconAndName.c_str(), false, 0, buttonSize)) m_currentDir /= entry.path().filename();
					ImGui::PopStyleVar();

				}
				else {

					// draw button
					ImGui::PushStyleVar(ImGuiStyleVar_SeparatorTextAlign, ImVec2(0.0f, 0.5f));
					if (ImGui::Selectable(iconAndName.c_str(), false, 0, buttonSize)) {}
					ImGui::PopStyleVar();

					// other stuff
					str formattedSize = formatBytes(size);
					if (handle) {

						// drag and drop items.
						if (ImGui::BeginDragDropSource()) {
							str path = relative_path.string();
							const char* type = nullptr;

							switch (view.metadata.type) {
								case AssetMetadata::AssetType::TEXTURE: type = ContentBrowserItemImage; break;
								case AssetMetadata::AssetType::FONT: type = ContentBrowserItemFont; break;
								case AssetMetadata::AssetType::MODEL: type = ContentBrowserItemModel; break;
								case AssetMetadata::AssetType::SHADER: type = ContentBrowserItemShader; break;
								case AssetMetadata::AssetType::MATERIAL: type = ContentBrowserItemMaterial; break;
								default: break;
							}

							if (type) ImGui::SetDragDropPayload(type, path.c_str(), path.size() + 1, ImGuiCond_Once);
							ImGui::EndDragDropSource();
						}

						// draw tooltip.
						if (ImGui::BeginItemTooltip()) {
							ImGui::Text("name: %s\nsize: %s\nhandle: %d", name.c_str(), formattedSize.c_str(), handle.id);
							ImGui::EndTooltip();
						}
					}
					else {

						// draw tooltip.
						if (ImGui::BeginItemTooltip()) {
							ImGui::Text("name: %s\nsize: %s", name.c_str(), formattedSize.c_str());
							ImGui::EndTooltip();
						}
					}
				}
			}
		}
		ImGui::End();
	}

} // mk