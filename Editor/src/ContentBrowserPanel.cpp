#include <ContentBrowserPanel.hpp>
#include <Editor.hpp>
#include <imgui.h>
#include <IconsFontAwesome7.h>

#include <filesystem>

namespace MK {

	ContentBrowserPanel::ContentBrowserPanel(EditorContext* context) : EditorPanel(context) {}

	// a map of extension to index
	static std::unordered_map<str, AssetMetadata::AssetType> extensionToIndex = {
		{".png", AssetMetadata::AssetType::TEXTURE},
		{".jpg", AssetMetadata::AssetType::TEXTURE},
		{".jpeg", AssetMetadata::AssetType::TEXTURE},
		{".ttf", AssetMetadata::AssetType::FONT},
		{".glb", AssetMetadata::AssetType::MODEL},
		{".gltf", AssetMetadata::AssetType::MODEL},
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

				// extra information
				str absolute_path = std::filesystem::absolute(entry).string();
				str relative_path = entry.path().string();
				str name = entry.path().filename().string();
				str extension = (entry.path().has_extension()) ? entry.path().extension().string() : "none";
				bool isDir = entry.is_directory();
				u64 filesize = isDir ? 0 : std::filesystem::file_size(entry);
				AssetMetadata::AssetType type = (extensionToIndex.find(extension) != extensionToIndex.end()) ? extensionToIndex[extension] : AssetMetadata::AssetType::MATERIAL;
				str icon = ICON_FA_FOLDER;

				if (!isDir) {
					switch (type) {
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

				// draw button.
				str btnText = icon + " " + name.c_str();
				if (ImGui::Button(btnText.c_str())) {
					if (isDir) {
						m_currentDir /= entry.path().filename();
					}
					else {

					}
				}

				// draw tooltip.
				if (ImGui::BeginItemTooltip()) {
					switch (type) {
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
					ImGui::EndTooltip();
				}

			}

		}
		ImGui::End();
	}

} // MK