#pragma once

#include <Meka/Meka.hpp>
#include "EditorPanel.hpp"

namespace MK {

	class ContentBrowserPanel : public EditorPanel {
	public:
		ContentBrowserPanel(EditorContext* context);

		virtual void draw() override;

	private:
		path m_assetsDir = "assets";
		path m_currentDir = m_assetsDir;
	};

} // MK