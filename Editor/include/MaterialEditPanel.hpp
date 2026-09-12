#pragma once

#include <Meka/Meka.hpp>
#include <EditorPanel.hpp>

namespace mk {

    class MaterialEditPanel : public EditorPanel {
    public:
		MaterialEditPanel(EditorContext* context);
		virtual void draw() override;

    private:
    };

} // mk