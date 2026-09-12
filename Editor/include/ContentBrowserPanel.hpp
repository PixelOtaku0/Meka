#pragma once

#include <Meka/Meka.hpp>
#include <EditorPanel.hpp>

namespace mk {

	// content browser drag-drop item stuff.
	constexpr char ContentBrowserItemImage[] = "CONTENT_BROWSER_ITEM_IMAGE";
	constexpr char ContentBrowserItemShader[] = "CONTENT_BROWSER_ITEM_SHADER";
	constexpr char ContentBrowserItemFont[] = "CONTENT_BROWSER_ITEM_FONT";
	constexpr char ContentBrowserItemModel[] = "CONTENT_BROWSER_ITEM_MODEL";
	constexpr char ContentBrowserItemMaterial[] = "CONTENT_BROWSER_ITEM_MATERIAL";

	void ContentBrowserPanelDraw(struct EditorContext* context);

} // mk