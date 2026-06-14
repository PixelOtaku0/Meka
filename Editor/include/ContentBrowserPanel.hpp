#pragma once

#include <Meka/Meka.hpp>
#include "EditorPanel.hpp"

namespace MK {

	// content browser drag-drop item stuff.
	constexpr char ContentBrowserItemImage[] = "CONTENT_BROWSER_ITEM_IMAGE";
	constexpr char ContentBrowserItemShader[] = "CONTENT_BROWSER_ITEM_SHADER";
	constexpr char ContentBrowserItemFont[] = "CONTENT_BROWSER_ITEM_FONT";
	constexpr char ContentBrowserItemModel[] = "CONTENT_BROWSER_ITEM_MODEL";
	constexpr char ContentBrowserItemMaterial[] = "CONTENT_BROWSER_ITEM_MATERIAL";

	class ContentBrowserPanel : public EditorPanel {
	public:
		ContentBrowserPanel(EditorContext* context);

		virtual void draw() override;

	private:
		path m_assetsDir = "assets";
		path m_currentDir = m_assetsDir;
	};

} // MK