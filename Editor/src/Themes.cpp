#include <Themes.hpp>
#include <imgui.h>

namespace mk {
    
    using ThemeFunc = void(*)();

    static ThemeFunc themeFunctions[] {

        // "Classic" theme from ImThemes
        []() {
            ImGuiStyle& style = ImGui::GetStyle();
            
            style.Colors[ImGuiCol_Text] = ImVec4(0.8980392f, 0.8980392f, 0.8980392f, 1.0f);
            style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.6f, 0.6f, 0.6f, 1.0f);
            style.Colors[ImGuiCol_WindowBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.85f);
            style.Colors[ImGuiCol_ChildBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_PopupBg] = ImVec4(0.10980392f, 0.10980392f, 0.13725491f, 0.92f);
            style.Colors[ImGuiCol_Border] = ImVec4(0.49803922f, 0.49803922f, 0.49803922f, 0.5f);
            style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_FrameBg] = ImVec4(0.42745098f, 0.42745098f, 0.42745098f, 0.39f);
            style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.46666667f, 0.46666667f, 0.6862745f, 0.4f);
            style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.41960785f, 0.40784314f, 0.6392157f, 0.69f);
            style.Colors[ImGuiCol_TitleBg] = ImVec4(0.26666668f, 0.26666668f, 0.5372549f, 0.83f);
            style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.31764707f, 0.31764707f, 0.627451f, 0.87f);
            style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.4f, 0.4f, 0.8f, 0.2f);
            style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.4f, 0.4f, 0.54901963f, 0.8f);
            style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.2f, 0.24705882f, 0.29803923f, 0.6f);
            style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.4f, 0.4f, 0.8f, 0.3f);
            style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.4f, 0.4f, 0.8f, 0.4f);
            style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.40784314f, 0.3882353f, 0.8f, 0.6f);
            style.Colors[ImGuiCol_CheckMark] = ImVec4(0.26f, 0.59f, 0.98f, 1.0f);
            style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.24f, 0.52f, 0.88f, 1.0f);
            style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.26f, 0.59f, 0.98f, 1.0f);
            style.Colors[ImGuiCol_Button] = ImVec4(0.34901962f, 0.4f, 0.60784316f, 0.62f);
            style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.4f, 0.47843137f, 0.70980394f, 0.79f);
            style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.45882353f, 0.5372549f, 0.8f, 1.0f);
            style.Colors[ImGuiCol_Header] = ImVec4(0.4f, 0.4f, 0.8980392f, 0.45f);
            style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.44705883f, 0.44705883f, 0.8980392f, 0.8f);
            style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.5294118f, 0.5294118f, 0.8666667f, 0.8f);
            style.Colors[ImGuiCol_Separator] = ImVec4(0.49803922f, 0.49803922f, 0.49803922f, 0.6f);
            style.Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.6f, 0.6f, 0.69803923f, 1.0f);
            style.Colors[ImGuiCol_SeparatorActive] = ImVec4(0.69803923f, 0.69803923f, 0.8980392f, 1.0f);
            style.Colors[ImGuiCol_ResizeGrip] = ImVec4(1.0f, 1.0f, 1.0f, 0.1f);
            style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.7764706f, 0.81960785f, 1.0f, 0.6f);
            style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.7764706f, 0.81960785f, 1.0f, 0.9f);
            style.Colors[ImGuiCol_Tab] = ImVec4(0.33333334f, 0.33333334f, 0.68235296f, 0.786f);
            style.Colors[ImGuiCol_TabHovered] = ImVec4(0.44705883f, 0.44705883f, 0.8980392f, 0.8f);
            style.Colors[ImGuiCol_TabActive] = ImVec4(0.40392157f, 0.40392157f, 0.7254902f, 0.842f);
            style.Colors[ImGuiCol_TabUnfocused] = ImVec4(0.28235295f, 0.28235295f, 0.5686275f, 0.8212f);
            style.Colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.34901962f, 0.34901962f, 0.6509804f, 0.8372f);
            style.Colors[ImGuiCol_PlotLines] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
            style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(0.8980392f, 0.69803923f, 0.0f, 1.0f);
            style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.8980392f, 0.69803923f, 0.0f, 1.0f);
            style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.0f, 0.6f, 0.0f, 1.0f);
            style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(0.26666668f, 0.26666668f, 0.3764706f, 1.0f);
            style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(0.30980393f, 0.30980393f, 0.44705883f, 1.0f);
            style.Colors[ImGuiCol_TableBorderLight] = ImVec4(0.25882354f, 0.25882354f, 0.2784314f, 1.0f);
            style.Colors[ImGuiCol_TableRowBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.0f, 1.0f, 1.0f, 0.07f);
            style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.0f, 0.0f, 1.0f, 0.35f);
            style.Colors[ImGuiCol_DragDropTarget] = ImVec4(1.0f, 1.0f, 0.0f, 0.9f);
            style.Colors[ImGuiCol_NavHighlight] = ImVec4(0.44705883f, 0.44705883f, 0.8980392f, 0.8f);
            style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.0f, 1.0f, 1.0f, 0.7f);
            style.Colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.8f, 0.8f, 0.8f, 0.2f);
            style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.2f, 0.2f, 0.2f, 0.35f);
        },

        // "Dark" theme from ImThemes
        []() {
            ImGuiStyle& style = ImGui::GetStyle();
            
            style.Colors[ImGuiCol_Text] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
            style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.49803922f, 0.49803922f, 0.49803922f, 1.0f);
            style.Colors[ImGuiCol_WindowBg] = ImVec4(0.05882353f, 0.05882353f, 0.05882353f, 0.94f);
            style.Colors[ImGuiCol_ChildBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_PopupBg] = ImVec4(0.078431375f, 0.078431375f, 0.078431375f, 0.94f);
            style.Colors[ImGuiCol_Border] = ImVec4(0.42745098f, 0.42745098f, 0.49803922f, 0.5f);
            style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_FrameBg] = ImVec4(0.15686275f, 0.28627452f, 0.47843137f, 0.54f);
            style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.4f);
            style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.67f);
            style.Colors[ImGuiCol_TitleBg] = ImVec4(0.039215688f, 0.039215688f, 0.039215688f, 1.0f);
            style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.15686275f, 0.28627452f, 0.47843137f, 1.0f);
            style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.0f, 0.0f, 0.0f, 0.51f);
            style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.13725491f, 0.13725491f, 0.13725491f, 1.0f);
            style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.019607844f, 0.019607844f, 0.019607844f, 0.53f);
            style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.30980393f, 0.30980393f, 0.30980393f, 1.0f);
            style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.40784314f, 0.40784314f, 0.40784314f, 1.0f);
            style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.50980395f, 0.50980395f, 0.50980395f, 1.0f);
            style.Colors[ImGuiCol_CheckMark] = ImVec4(0.26f, 0.59f, 0.98f, 1.0f);
            style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.24f, 0.52f, 0.88f, 1.0f);
            style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.26f, 0.59f, 0.98f, 1.0f);
            style.Colors[ImGuiCol_Button] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.4f);
            style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 1.0f);
            style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.05882353f, 0.5294118f, 0.9764706f, 1.0f);
            style.Colors[ImGuiCol_Header] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.31f);
            style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.8f);
            style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 1.0f);
            style.Colors[ImGuiCol_Separator] = ImVec4(0.42745098f, 0.42745098f, 0.49803922f, 0.5f);
            style.Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.09803922f, 0.4f, 0.7490196f, 0.78f);
            style.Colors[ImGuiCol_SeparatorActive] = ImVec4(0.09803922f, 0.4f, 0.7490196f, 1.0f);
            style.Colors[ImGuiCol_ResizeGrip] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.2f);
            style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.67f);
            style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.95f);
            style.Colors[ImGuiCol_Tab] = ImVec4(0.1764706f, 0.34901962f, 0.5764706f, 0.862f);
            style.Colors[ImGuiCol_TabHovered] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.8f);
            style.Colors[ImGuiCol_TabActive] = ImVec4(0.19607843f, 0.40784314f, 0.6784314f, 1.0f);
            style.Colors[ImGuiCol_TabUnfocused] = ImVec4(0.06666667f, 0.101960786f, 0.14509805f, 0.9724f);
            style.Colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.13333334f, 0.25882354f, 0.42352942f, 1.0f);
            style.Colors[ImGuiCol_PlotLines] = ImVec4(0.60784316f, 0.60784316f, 0.60784316f, 1.0f);
            style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.0f, 0.42745098f, 0.34901962f, 1.0f);
            style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.8980392f, 0.69803923f, 0.0f, 1.0f);
            style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.0f, 0.6f, 0.0f, 1.0f);
            style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(0.1882353f, 0.1882353f, 0.2f, 1.0f);
            style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(0.30980393f, 0.30980393f, 0.34901962f, 1.0f);
            style.Colors[ImGuiCol_TableBorderLight] = ImVec4(0.22745098f, 0.22745098f, 0.24705882f, 1.0f);
            style.Colors[ImGuiCol_TableRowBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.0f, 1.0f, 1.0f, 0.06f);
            style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.35f);
            style.Colors[ImGuiCol_DragDropTarget] = ImVec4(1.0f, 1.0f, 0.0f, 0.9f);
            style.Colors[ImGuiCol_NavHighlight] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 1.0f);
            style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.0f, 1.0f, 1.0f, 0.7f);
            style.Colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.8f, 0.8f, 0.8f, 0.2f);
            style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.8f, 0.8f, 0.8f, 0.35f);
        },
        
        // "Light" theme from ImThemes
        []() {
            ImGuiStyle& style = ImGui::GetStyle();
            
            style.Colors[ImGuiCol_Text] = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
            style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.6f, 0.6f, 0.6f, 1.0f);
            style.Colors[ImGuiCol_WindowBg] = ImVec4(0.9372549f, 0.9372549f, 0.9372549f, 1.0f);
            style.Colors[ImGuiCol_ChildBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_PopupBg] = ImVec4(1.0f, 1.0f, 1.0f, 0.98f);
            style.Colors[ImGuiCol_Border] = ImVec4(0.0f, 0.0f, 0.0f, 0.3f);
            style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_FrameBg] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
            style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.4f);
            style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.67f);
            style.Colors[ImGuiCol_TitleBg] = ImVec4(0.95686275f, 0.95686275f, 0.95686275f, 1.0f);
            style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.81960785f, 0.81960785f, 0.81960785f, 1.0f);
            style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(1.0f, 1.0f, 1.0f, 0.51f);
            style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.85882354f, 0.85882354f, 0.85882354f, 1.0f);
            style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.9764706f, 0.9764706f, 0.9764706f, 0.53f);
            style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.6862745f, 0.6862745f, 0.6862745f, 0.8f);
            style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.4862745f, 0.4862745f, 0.4862745f, 0.8f);
            style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.4862745f, 0.4862745f, 0.4862745f, 1.0f);
            style.Colors[ImGuiCol_CheckMark] = ImVec4(0.26f, 0.59f, 0.98f, 1.0f);
            style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.24f, 0.52f, 0.88f, 1.0f);
            style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.26f, 0.59f, 0.98f, 1.0f);
            style.Colors[ImGuiCol_Button] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.4f);
            style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 1.0f);
            style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.05882353f, 0.5294118f, 0.9764706f, 1.0f);
            style.Colors[ImGuiCol_Header] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.31f);
            style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.8f);
            style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 1.0f);
            style.Colors[ImGuiCol_Separator] = ImVec4(0.3882353f, 0.3882353f, 0.3882353f, 0.62f);
            style.Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.13725491f, 0.4392157f, 0.8f, 0.78f);
            style.Colors[ImGuiCol_SeparatorActive] = ImVec4(0.13725491f, 0.4392157f, 0.8f, 1.0f);
            style.Colors[ImGuiCol_ResizeGrip] = ImVec4(0.34901962f, 0.34901962f, 0.34901962f, 0.17f);
            style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.67f);
            style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.95f);
            style.Colors[ImGuiCol_Tab] = ImVec4(0.7607843f, 0.79607844f, 0.8352941f, 0.931f);
            style.Colors[ImGuiCol_TabHovered] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.8f);
            style.Colors[ImGuiCol_TabActive] = ImVec4(0.5921569f, 0.7254902f, 0.88235295f, 1.0f);
            style.Colors[ImGuiCol_TabUnfocused] = ImVec4(0.91764706f, 0.9254902f, 0.93333334f, 0.9862f);
            style.Colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.7411765f, 0.81960785f, 0.9137255f, 1.0f);
            style.Colors[ImGuiCol_PlotLines] = ImVec4(0.3882353f, 0.3882353f, 0.3882353f, 1.0f);
            style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.0f, 0.42745098f, 0.34901962f, 1.0f);
            style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.8980392f, 0.69803923f, 0.0f, 1.0f);
            style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.0f, 0.44705883f, 0.0f, 1.0f);
            style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(0.7764706f, 0.8666667f, 0.9764706f, 1.0f);
            style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(0.5686275f, 0.5686275f, 0.6392157f, 1.0f);
            style.Colors[ImGuiCol_TableBorderLight] = ImVec4(0.6784314f, 0.6784314f, 0.7372549f, 1.0f);
            style.Colors[ImGuiCol_TableRowBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(0.29803923f, 0.29803923f, 0.29803923f, 0.09f);
            style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.35f);
            style.Colors[ImGuiCol_DragDropTarget] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.95f);
            style.Colors[ImGuiCol_NavHighlight] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.8f);
            style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(0.69803923f, 0.69803923f, 0.69803923f, 0.7f);
            style.Colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.2f, 0.2f, 0.2f, 0.2f);
            style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.2f, 0.2f, 0.2f, 0.35f);
        },

        // "Cherry" theme from ImThemes
        []() {
            ImGuiStyle& style = ImGui::GetStyle();
            
            style.Colors[ImGuiCol_Text] = ImVec4(0.85882354f, 0.92941177f, 0.8862745f, 0.88f);
            style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.85882354f, 0.92941177f, 0.8862745f, 0.28f);
            style.Colors[ImGuiCol_WindowBg] = ImVec4(0.12941177f, 0.13725491f, 0.16862746f, 1.0f);
            style.Colors[ImGuiCol_ChildBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_PopupBg] = ImVec4(0.2f, 0.21960784f, 0.26666668f, 0.9f);
            style.Colors[ImGuiCol_Border] = ImVec4(0.5372549f, 0.47843137f, 0.25490198f, 0.162f);
            style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_FrameBg] = ImVec4(0.2f, 0.21960784f, 0.26666668f, 1.0f);
            style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.45490196f, 0.19607843f, 0.29803923f, 0.78f);
            style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.45490196f, 0.19607843f, 0.29803923f, 1.0f);
            style.Colors[ImGuiCol_TitleBg] = ImVec4(0.23137255f, 0.2f, 0.27058825f, 1.0f);
            style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.5019608f, 0.07450981f, 0.25490198f, 1.0f);
            style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.2f, 0.21960784f, 0.26666668f, 0.75f);
            style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.2f, 0.21960784f, 0.26666668f, 0.47f);
            style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.2f, 0.21960784f, 0.26666668f, 1.0f);
            style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.08627451f, 0.14901961f, 0.15686275f, 1.0f);
            style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.45490196f, 0.19607843f, 0.29803923f, 0.78f);
            style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.45490196f, 0.19607843f, 0.29803923f, 1.0f);
            style.Colors[ImGuiCol_CheckMark] = ImVec4(0.26f, 0.59f, 0.98f, 1.0f);
            style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.24f, 0.52f, 0.88f, 1.0f);
            style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.26f, 0.59f, 0.98f, 1.0f);
            style.Colors[ImGuiCol_Button] = ImVec4(0.46666667f, 0.76862746f, 0.827451f, 0.14f);
            style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.45490196f, 0.19607843f, 0.29803923f, 0.86f);
            style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.45490196f, 0.19607843f, 0.29803923f, 1.0f);
            style.Colors[ImGuiCol_Header] = ImVec4(0.45490196f, 0.19607843f, 0.29803923f, 0.76f);
            style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.45490196f, 0.19607843f, 0.29803923f, 0.86f);
            style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.5019608f, 0.07450981f, 0.25490198f, 1.0f);
            style.Colors[ImGuiCol_Separator] = ImVec4(0.42745098f, 0.42745098f, 0.49803922f, 0.5f);
            style.Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.09803922f, 0.4f, 0.7490196f, 0.78f);
            style.Colors[ImGuiCol_SeparatorActive] = ImVec4(0.09803922f, 0.4f, 0.7490196f, 1.0f);
            style.Colors[ImGuiCol_ResizeGrip] = ImVec4(0.46666667f, 0.76862746f, 0.827451f, 0.04f);
            style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.45490196f, 0.19607843f, 0.29803923f, 0.78f);
            style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.45490196f, 0.19607843f, 0.29803923f, 1.0f);
            style.Colors[ImGuiCol_Tab] = ImVec4(0.1764706f, 0.34901962f, 0.5764706f, 0.862f);
            style.Colors[ImGuiCol_TabHovered] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.8f);
            style.Colors[ImGuiCol_TabActive] = ImVec4(0.19607843f, 0.40784314f, 0.6784314f, 1.0f);
            style.Colors[ImGuiCol_TabUnfocused] = ImVec4(0.06666667f, 0.101960786f, 0.14509805f, 0.9724f);
            style.Colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.13333334f, 0.25882354f, 0.42352942f, 1.0f);
            style.Colors[ImGuiCol_PlotLines] = ImVec4(0.85882354f, 0.92941177f, 0.8862745f, 0.63f);
            style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(0.45490196f, 0.19607843f, 0.29803923f, 1.0f);
            style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.85882354f, 0.92941177f, 0.8862745f, 0.63f);
            style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(0.45490196f, 0.19607843f, 0.29803923f, 1.0f);
            style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(0.1882353f, 0.1882353f, 0.2f, 1.0f);
            style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(0.30980393f, 0.30980393f, 0.34901962f, 1.0f);
            style.Colors[ImGuiCol_TableBorderLight] = ImVec4(0.22745098f, 0.22745098f, 0.24705882f, 1.0f);
            style.Colors[ImGuiCol_TableRowBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.0f, 1.0f, 1.0f, 0.06f);
            style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.45490196f, 0.19607843f, 0.29803923f, 0.43f);
            style.Colors[ImGuiCol_DragDropTarget] = ImVec4(1.0f, 1.0f, 0.0f, 0.9f);
            style.Colors[ImGuiCol_NavHighlight] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 1.0f);
            style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.0f, 1.0f, 1.0f, 0.7f);
            style.Colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.8f, 0.8f, 0.8f, 0.2f);
            style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.8f, 0.8f, 0.8f, 0.35f);
        },

        // "Enemymouse" theme by 'enemymouse' from ImThemes
        []() {
            ImGuiStyle& style = ImGui::GetStyle();
        
            style.Colors[ImGuiCol_Text] = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
            style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.0f, 0.4f, 0.40784314f, 1.0f);
            style.Colors[ImGuiCol_WindowBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.83f);
            style.Colors[ImGuiCol_ChildBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_PopupBg] = ImVec4(0.15686275f, 0.23921569f, 0.21960784f, 0.6f);
            style.Colors[ImGuiCol_Border] = ImVec4(0.0f, 1.0f, 1.0f, 0.65f);
            style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_FrameBg] = ImVec4(0.4392157f, 0.8f, 0.8f, 0.18f);
            style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.4392157f, 0.8f, 0.8f, 0.27f);
            style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.4392157f, 0.80784315f, 0.85882354f, 0.66f);
            style.Colors[ImGuiCol_TitleBg] = ImVec4(0.13725491f, 0.1764706f, 0.20784314f, 0.73f);
            style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.0f, 1.0f, 1.0f, 0.27f);
            style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.0f, 0.0f, 0.0f, 0.54f);
            style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.2f);
            style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.21960784f, 0.28627452f, 0.29803923f, 0.71f);
            style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.0f, 1.0f, 1.0f, 0.44f);
            style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.0f, 1.0f, 1.0f, 0.74f);
            style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
            style.Colors[ImGuiCol_CheckMark] = ImVec4(0.0f, 1.0f, 1.0f, 0.68f);
            style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.0f, 1.0f, 1.0f, 0.36f);
            style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.0f, 1.0f, 1.0f, 0.76f);
            style.Colors[ImGuiCol_Button] = ImVec4(0.0f, 0.64705884f, 0.64705884f, 0.46f);
            style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.007843138f, 1.0f, 1.0f, 0.43f);
            style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.0f, 1.0f, 1.0f, 0.62f);
            style.Colors[ImGuiCol_Header] = ImVec4(0.0f, 1.0f, 1.0f, 0.33f);
            style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.0f, 1.0f, 1.0f, 0.42f);
            style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.0f, 1.0f, 1.0f, 0.54f);
            style.Colors[ImGuiCol_Separator] = ImVec4(0.0f, 0.49803922f, 0.49803922f, 0.33f);
            style.Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.0f, 0.49803922f, 0.49803922f, 0.47f);
            style.Colors[ImGuiCol_SeparatorActive] = ImVec4(0.0f, 0.69803923f, 0.69803923f, 1.0f);
            style.Colors[ImGuiCol_ResizeGrip] = ImVec4(0.0f, 1.0f, 1.0f, 0.54f);
            style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.0f, 1.0f, 1.0f, 0.74f);
            style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
            style.Colors[ImGuiCol_Tab] = ImVec4(0.1764706f, 0.34901962f, 0.5764706f, 0.862f);
            style.Colors[ImGuiCol_TabHovered] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.8f);
            style.Colors[ImGuiCol_TabActive] = ImVec4(0.19607843f, 0.40784314f, 0.6784314f, 1.0f);
            style.Colors[ImGuiCol_TabUnfocused] = ImVec4(0.06666667f, 0.101960786f, 0.14509805f, 0.9724f);
            style.Colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.13333334f, 0.25882354f, 0.42352942f, 1.0f);
            style.Colors[ImGuiCol_PlotLines] = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
            style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
            style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
            style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(0.0f, 1.0f, 1.0f, 1.0f);
            style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(0.1882353f, 0.1882353f, 0.2f, 1.0f);
            style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(0.30980393f, 0.30980393f, 0.34901962f, 1.0f);
            style.Colors[ImGuiCol_TableBorderLight] = ImVec4(0.22745098f, 0.22745098f, 0.24705882f, 1.0f);
            style.Colors[ImGuiCol_TableRowBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.0f, 1.0f, 1.0f, 0.06f);
            style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.0f, 1.0f, 1.0f, 0.22f);
            style.Colors[ImGuiCol_DragDropTarget] = ImVec4(1.0f, 1.0f, 0.0f, 0.9f);
            style.Colors[ImGuiCol_NavHighlight] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 1.0f);
            style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.0f, 1.0f, 1.0f, 0.7f);
            style.Colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.8f, 0.8f, 0.8f, 0.2f);
            style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.039215688f, 0.09803922f, 0.08627451f, 0.51f);
        },

        // "SpaceCoffee" theme from ImThemes
        []() {
            ImGuiStyle& style = ImGui::GetStyle();
            
            style.Colors[ImGuiCol_Text] = ImVec4(0.9019608f, 0.8862745f, 0.8745098f, 1.0f);
            style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.4862745f, 0.47058824f, 0.45882353f, 1.0f);
            style.Colors[ImGuiCol_WindowBg] = ImVec4(0.10980392f, 0.105882354f, 0.101960786f, 1.0f);
            style.Colors[ImGuiCol_ChildBg] = ImVec4(0.12156863f, 0.11764706f, 0.11372549f, 1.0f);
            style.Colors[ImGuiCol_PopupBg] = ImVec4(0.17254902f, 0.16862746f, 0.16470589f, 1.0f);
            style.Colors[ImGuiCol_Border] = ImVec4(0.5372549f, 0.47843137f, 0.25490198f, 0.162f);
            style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_FrameBg] = ImVec4(0.16470589f, 0.16078432f, 0.15686275f, 1.0f);
            style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.22745098f, 0.22352941f, 0.21568628f, 1.0f);
            style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.2901961f, 0.2784314f, 0.26666668f, 1.0f);
            style.Colors[ImGuiCol_TitleBg] = ImVec4(0.28235295f, 0.2560912f, 0.17605537f, 1.0f);
            style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.42352942f, 0.3710059f, 0.21093425f, 1.0f);
            style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.2f, 0.21960784f, 0.26666668f, 0.75f);
            style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.2f, 0.21960784f, 0.26666668f, 0.47f);
            style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.2f, 0.21960784f, 0.26666668f, 1.0f);
            style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.1254902f, 0.105851784f, 0.093994625f, 1.0f);
            style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.45490196f, 0.4153407f, 0.19623221f, 0.78039217f);
            style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.45490196f, 0.4153407f, 0.19623221f, 1.0f);
            style.Colors[ImGuiCol_CheckMark] = ImVec4(0.3529412f, 0.7607843f, 0.8392157f, 1.0f);
            style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.3019608f, 0.6509804f, 0.72156864f, 1.0f);
            style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.3529412f, 0.7607843f, 0.8392157f, 1.0f);
            style.Colors[ImGuiCol_Button] = ImVec4(0.22745098f, 0.22352941f, 0.21568628f, 1.0f);
            style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.2901961f, 0.2784314f, 0.26666668f, 1.0f);
            style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.8980392f, 0.58647037f, 0.3345636f, 1.0f);
            style.Colors[ImGuiCol_Header] = ImVec4(0.18431373f, 0.16091204f, 0.1380546f, 1.0f);
            style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.22745098f, 0.21568628f, 0.20784314f, 1.0f);
            style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.4f, 0.3418685f, 0.25882354f, 1.0f);
            style.Colors[ImGuiCol_Separator] = ImVec4(0.18431373f, 0.18039216f, 0.1764706f, 1.0f);
            style.Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.3019608f, 0.6509804f, 0.72156864f, 1.0f);
            style.Colors[ImGuiCol_SeparatorActive] = ImVec4(0.3529412f, 0.7607843f, 0.8392157f, 1.0f);
            style.Colors[ImGuiCol_ResizeGrip] = ImVec4(0.3019608f, 0.6509804f, 0.72156864f, 1.0f);
            style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.3529412f, 0.7607843f, 0.8392157f, 1.0f);
            style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.8392157f, 0.47843137f, 0.18039216f, 1.0f);
            style.Colors[ImGuiCol_Tab] = ImVec4(0.18431373f, 0.16078432f, 0.13725491f, 1.0f);
            style.Colors[ImGuiCol_TabHovered] = ImVec4(0.22745098f, 0.21568628f, 0.20784314f, 1.0f);
            style.Colors[ImGuiCol_TabActive] = ImVec4(0.4f, 0.34117648f, 0.25882354f, 1.0f);
            style.Colors[ImGuiCol_TabUnfocused] = ImVec4(0.16470589f, 0.15294118f, 0.14509805f, 1.0f);
            style.Colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.22745098f, 0.21568628f, 0.20784314f, 1.0f);
            style.Colors[ImGuiCol_PlotLines] = ImVec4(0.85882354f, 0.92941177f, 0.8862745f, 0.63f);
            style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(0.45490196f, 0.39099532f, 0.19623221f, 1.0f);
            style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.85882354f, 0.92941177f, 0.8862745f, 0.63f);
            style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(0.45490196f, 0.39099532f, 0.19623221f, 1.0f);
            style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(0.18431373f, 0.16078432f, 0.13725491f, 1.0f);
            style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(0.30980393f, 0.30980393f, 0.34901962f, 1.0f);
            style.Colors[ImGuiCol_TableBorderLight] = ImVec4(0.22745098f, 0.22745098f, 0.24705882f, 1.0f);
            style.Colors[ImGuiCol_TableRowBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.0f, 1.0f, 1.0f, 0.06f);
            style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.45490196f, 0.43744045f, 0.3407305f, 0.43137255f);
            style.Colors[ImGuiCol_DragDropTarget] = ImVec4(0.8705883f, 1.0f, 0.0f, 0.9019608f);
            style.Colors[ImGuiCol_NavHighlight] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 1.0f);
            style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.0f, 1.0f, 1.0f, 0.7f);
            style.Colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.8f, 0.8f, 0.8f, 0.2f);
            style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.8f, 0.8f, 0.8f, 0.35f);
        },
        
        // "Dark2" theme (Fork of Rounded Visual Studio style from ImThemes)
        []() {
            ImGuiStyle& style = ImGui::GetStyle();

            ImVec4 hoveredColor(.19f, .37f, .55f, 1.00f);
            ImVec4 activeColor(.06f, .53f, .98f, 1.00f);

            style.Colors[ImGuiCol_Text] = { 1.00f, 1.00f, 1.00f, 1.00f };
            style.Colors[ImGuiCol_TextDisabled] = { .50f, .50f, .50f, 1.00f };
            style.Colors[ImGuiCol_WindowBg] = { .17f, .17f, .18f, 1.f };
            style.Colors[ImGuiCol_ChildBg] = { .17f, .17f, .18f, .00f };
            style.Colors[ImGuiCol_PopupBg] = { .14f, .14f, .16f, 1.f };
            style.Colors[ImGuiCol_Border] = { .15f, .16f, .17f, 1.00f };
            style.Colors[ImGuiCol_BorderShadow] = { .10f, .11f, .11f, 1.00f };
            style.Colors[ImGuiCol_FrameBg] = { .10f, .11f, .11f, 1.00f };
            style.Colors[ImGuiCol_FrameBgHovered] = hoveredColor;
            style.Colors[ImGuiCol_FrameBgActive] = { .10f, .11f, .11f, 1.00f };
            style.Colors[ImGuiCol_TitleBg] = { .08f, .08f, .09f, 1.00f };
            style.Colors[ImGuiCol_TitleBgActive] = { .08f, .08f, .09f, 1.00f };
            style.Colors[ImGuiCol_TitleBgCollapsed] = { .08f, .08f, .09f, 1.00f };
            style.Colors[ImGuiCol_MenuBarBg] = { .08f, .08f, .09f, 1.00f };
            style.Colors[ImGuiCol_ScrollbarBg] = { .10f, .11f, .11f, 1.00f };
            style.Colors[ImGuiCol_ScrollbarGrab] = { .31f, .31f, .31f, 1.00f };
            style.Colors[ImGuiCol_ScrollbarGrabHovered] = hoveredColor;
            style.Colors[ImGuiCol_ScrollbarGrabActive] = activeColor;
            style.Colors[ImGuiCol_CheckMark] = { .26f, .59f, .98f, 1.00f };
            style.Colors[ImGuiCol_SliderGrab] = { .24f, .24f, .25f, 1.00f };
            style.Colors[ImGuiCol_SliderGrabActive] = activeColor;
            style.Colors[ImGuiCol_Button] = { .24f, .24f, .25f, 1.00f };
            style.Colors[ImGuiCol_ButtonHovered] = hoveredColor;
            style.Colors[ImGuiCol_ButtonActive] = activeColor;
            style.Colors[ImGuiCol_Header] = { .10f, .11f, .11f, 1.00f };
            style.Colors[ImGuiCol_HeaderHovered] = hoveredColor;
            style.Colors[ImGuiCol_HeaderActive] = activeColor;
            style.Colors[ImGuiCol_Separator] = { .43f, .43f, .50f, .50f };
            style.Colors[ImGuiCol_SeparatorHovered] = hoveredColor;
            style.Colors[ImGuiCol_SeparatorActive] = activeColor;
            style.Colors[ImGuiCol_ResizeGrip] = { .26f, .59f, .98f, .20f };
            style.Colors[ImGuiCol_ResizeGripHovered] = hoveredColor;
            style.Colors[ImGuiCol_ResizeGripActive] = activeColor;
            style.Colors[ImGuiCol_Tab] = { .08f, .08f, .09f, 1.00f };
            style.Colors[ImGuiCol_TabHovered] = hoveredColor;
            style.Colors[ImGuiCol_TabSelected] = activeColor;// { .17f, .17f, .18f, 1.00f };
            style.Colors[ImGuiCol_TabDimmed] = { .08f, .08f, .09f, 1.00f };
            style.Colors[ImGuiCol_TabDimmedSelected] = { .17f, .17f, .18f, 1.00f };
            style.Colors[ImGuiCol_DockingPreview] = { .26f, .59f, .98f, .70f };
            style.Colors[ImGuiCol_DockingEmptyBg] = { .20f, .20f, .20f, 1.00f };
            style.Colors[ImGuiCol_PlotLines] = { .61f, .61f, .61f, 1.00f };
            style.Colors[ImGuiCol_PlotLinesHovered] = hoveredColor;
            style.Colors[ImGuiCol_PlotHistogram] = { .90f, .70f, .00f, 1.00f };
            style.Colors[ImGuiCol_PlotHistogramHovered] = hoveredColor;
            style.Colors[ImGuiCol_TableHeaderBg] = { .19f, .19f, .20f, 1.00f };
            style.Colors[ImGuiCol_TableBorderStrong] = { .31f, .31f, .35f, 1.00f };
            style.Colors[ImGuiCol_TableBorderLight] = { .23f, .23f, .25f, 1.00f };
            style.Colors[ImGuiCol_TableRowBg] = { .00f, .00f, .00f, .00f };
            style.Colors[ImGuiCol_TableRowBgAlt] = { 1.00f, 1.00f, 1.00f, .06f };
            style.Colors[ImGuiCol_TextSelectedBg] = { .26f, .59f, .98f, .35f };
            style.Colors[ImGuiCol_DragDropTarget] = { 1.00f, 1.00f, .00f, .90f };
            style.Colors[ImGuiCol_NavCursor] = { .26f, .59f, .98f, 1.00f };
            style.Colors[ImGuiCol_NavWindowingHighlight] = { 1.00f, 1.00f, 1.00f, .70f };
            style.Colors[ImGuiCol_NavWindowingDimBg] = { .80f, .80f, .80f, .20f };
            style.Colors[ImGuiCol_ModalWindowDimBg] = { .1f, .1f, .1f, .5f }; //{.80f, .80f, .80f, .35f};
        },

        // "Dracula" theme
        []() {
            ImGuiStyle& style = ImGui::GetStyle();
            
            style.Colors[ImGuiCol_Text] = ImVec4(0.97f, 0.97f, 0.95f, 1.00f);
            style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.38f, 0.45f, 0.64f, 1.00f);
            style.Colors[ImGuiCol_WindowBg] = ImVec4(0.16f, 0.16f, 0.21f, 1.00f);
            style.Colors[ImGuiCol_ChildBg] = ImVec4(0.16f, 0.16f, 0.21f, 0.00f);
            style.Colors[ImGuiCol_PopupBg] = ImVec4(0.16f, 0.16f, 0.21f, 0.96f);
            style.Colors[ImGuiCol_Border] = ImVec4(0.27f, 0.28f, 0.35f, 1.00f);
            style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
            style.Colors[ImGuiCol_FrameBg] = ImVec4(0.27f, 0.28f, 0.35f, 1.00f);
            style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.38f, 0.45f, 0.64f, 1.00f);
            style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.48f, 0.55f, 0.74f, 1.00f);
            style.Colors[ImGuiCol_TitleBg] = ImVec4(0.13f, 0.14f, 0.18f, 1.00f);
            style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.16f, 0.16f, 0.21f, 1.00f);
            style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.13f, 0.14f, 0.18f, 1.00f);
            style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.13f, 0.14f, 0.18f, 1.00f);
            style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.16f, 0.16f, 0.21f, 1.00f);
            style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.27f, 0.28f, 0.35f, 1.00f);
            style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.38f, 0.45f, 0.64f, 1.00f);
            style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.48f, 0.55f, 0.74f, 1.00f);
            style.Colors[ImGuiCol_CheckMark] = ImVec4(0.31f, 0.98f, 0.48f, 1.00f);
            style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.74f, 0.58f, 0.98f, 1.00f);
            style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.84f, 0.68f, 1.00f, 1.00f);
            style.Colors[ImGuiCol_Button] = ImVec4(0.27f, 0.28f, 0.35f, 1.00f);
            style.Colors[ImGuiCol_ButtonHovered] = ImVec4(1.00f, 0.47f, 0.78f, 1.00f);
            style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.80f, 0.37f, 0.62f, 1.00f);
            style.Colors[ImGuiCol_Header] = ImVec4(0.27f, 0.28f, 0.35f, 1.00f);
            style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.38f, 0.45f, 0.64f, 1.00f);
            style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.48f, 0.55f, 0.74f, 1.00f);
            style.Colors[ImGuiCol_Tab] = ImVec4(0.16f, 0.16f, 0.21f, 1.00f);
            style.Colors[ImGuiCol_TabHovered] = ImVec4(0.27f, 0.28f, 0.35f, 1.00f);
            style.Colors[ImGuiCol_TabActive] = ImVec4(0.27f, 0.28f, 0.35f, 1.00f);
            style.Colors[ImGuiCol_TabUnfocused] = ImVec4(0.13f, 0.14f, 0.18f, 1.00f);
            style.Colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.16f, 0.16f, 0.21f, 1.00f);
            style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(0.27f, 0.28f, 0.35f, 1.00f);
            style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(0.38f, 0.45f, 0.64f, 1.00f);
            style.Colors[ImGuiCol_TableBorderLight] = ImVec4(0.27f, 0.28f, 0.35f, 1.00f);
            style.Colors[ImGuiCol_PlotLines] = ImVec4(0.55f, 0.91f, 0.99f, 1.00f);
            style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.27f, 0.28f, 0.35f, 1.00f);
            style.Colors[ImGuiCol_NavHighlight] = ImVec4(0.74f, 0.58f, 0.98f, 1.00f);
            style.Colors[ImGuiCol_DockingPreview] = ImVec4(0.74f, 0.58f, 0.98f, 0.50f);
            style.Colors[ImGuiCol_DockingEmptyBg] = ImVec4(0.16f, 0.16f, 0.21f, 1.00f);
        },

        // "DX9" theme
        []() {
            ImGuiStyle& style = ImGui::GetStyle();
            
            style.Colors[ImGuiCol_Text] = ImVec4(0.90f, 0.90f, 0.90f, 0.90f);
            style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.60f, 0.60f, 0.60f, 1.00f);
            style.Colors[ImGuiCol_WindowBg] = ImVec4(0.09f, 0.09f, 0.15f, 1.00f);
            style.Colors[ImGuiCol_ChildBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
            style.Colors[ImGuiCol_PopupBg] = ImVec4(0.05f, 0.05f, 0.10f, 0.85f);
            style.Colors[ImGuiCol_Border] = ImVec4(0.70f, 0.70f, 0.70f, 0.65f);
            style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
            style.Colors[ImGuiCol_FrameBg] = ImVec4(0.00f, 0.00f, 0.01f, 1.00f);
            style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.90f, 0.80f, 0.80f, 0.40f);
            style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.90f, 0.65f, 0.65f, 0.45f);
            style.Colors[ImGuiCol_TitleBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.83f);
            style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.40f, 0.40f, 0.80f, 0.20f);
            style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.00f, 0.00f, 0.00f, 0.87f);
            style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.01f, 0.01f, 0.02f, 0.80f);
            style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.20f, 0.25f, 0.30f, 0.60f);
            style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.55f, 0.53f, 0.55f, 0.51f);
            style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.56f, 0.56f, 0.56f, 1.00f);
            style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.56f, 0.56f, 0.56f, 0.91f);
            // style.Colors[ImGuiCol_ComboBg] = ImVec4(0.1f, 0.1f, 0.1f, 0.99f);
            style.Colors[ImGuiCol_CheckMark] = ImVec4(0.90f, 0.90f, 0.90f, 0.83f);
            style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.70f, 0.70f, 0.70f, 0.62f);
            style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.30f, 0.30f, 0.30f, 0.84f);
            style.Colors[ImGuiCol_Button] = ImVec4(0.48f, 0.72f, 0.89f, 0.49f);
            style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.50f, 0.69f, 0.99f, 0.68f);
            style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.80f, 0.50f, 0.50f, 1.00f);
            style.Colors[ImGuiCol_Header] = ImVec4(0.30f, 0.69f, 1.00f, 0.53f);
            style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.44f, 0.61f, 0.86f, 1.00f);
            style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.38f, 0.62f, 0.83f, 1.00f);
            // style.Colors[ImGuiCol_Column] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
            // style.Colors[ImGuiCol_ColumnHovered] = ImVec4(0.70f, 0.60f, 0.60f, 1.00f);
            // style.Colors[ImGuiCol_ColumnActive] = ImVec4(0.90f, 0.70f, 0.70f, 1.00f);
            style.Colors[ImGuiCol_ResizeGrip] = ImVec4(1.00f, 1.00f, 1.00f, 0.85f);
            style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(1.00f, 1.00f, 1.00f, 0.60f);
            style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(1.00f, 1.00f, 1.00f, 0.90f);
            // style.Colors[ImGuiCol_CloseButton] = ImVec4(0.50f, 0.50f, 0.90f, 0.50f);
            // style.Colors[ImGuiCol_CloseButtonHovered] = ImVec4(0.70f, 0.70f, 0.90f, 0.60f);
            // style.Colors[ImGuiCol_CloseButtonActive] = ImVec4(0.70f, 0.70f, 0.70f, 1.00f);
            style.Colors[ImGuiCol_PlotLines] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
            style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
            style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
            style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.60f, 0.00f, 1.00f);
            style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.00f, 0.00f, 1.00f, 0.35f);
            // style.Colors[ImGuiCol_ModalWindowDarkening] = ImVec4(0.20f, 0.20f, 0.20f, 0.35f);
        },

        // "Gray" theme
        []() {
            ImGuiStyle& style = ImGui::GetStyle();
            
            constexpr auto ToRGBA = [](uint32_t argb) constexpr {
                return ImVec4 {
                    ((argb >> 16) & 0xFF) / 255.0f,
                    ((argb >> 8) & 0xFF) / 255.0f,
                    (argb & 0xFF) / 255.0f,
                    ((argb >> 24) & 0xFF) / 255.0f
                };
            };

            constexpr auto Lerp = [](const ImVec4& a, const ImVec4& b, float t) constexpr {
                return ImVec4 {
                    std::lerp(a.x, b.y, t),
                    std::lerp(a.y, b.y, t),
                    std::lerp(a.z, b.z, t),
                    std::lerp(a.w, b.w, t)
                };
            };
            
            style.Colors[ImGuiCol_Text] = ToRGBA(0xFFABB2BF);
            style.Colors[ImGuiCol_TextDisabled] = ToRGBA(0xFF565656);
            style.Colors[ImGuiCol_WindowBg] = ToRGBA(0xFF282C34);
            style.Colors[ImGuiCol_ChildBg] = ToRGBA(0xFF21252B);
            style.Colors[ImGuiCol_PopupBg] = ToRGBA(0xFF2E323A);
            style.Colors[ImGuiCol_Border] = ToRGBA(0xFF2E323A);
            style.Colors[ImGuiCol_BorderShadow] = ToRGBA(0x00000000);
            style.Colors[ImGuiCol_FrameBg] = style.Colors[ImGuiCol_ChildBg];
            style.Colors[ImGuiCol_FrameBgHovered] = ToRGBA(0xFF484C52);
            style.Colors[ImGuiCol_FrameBgActive] = ToRGBA(0xFF54575D);
            style.Colors[ImGuiCol_TitleBg] = style.Colors[ImGuiCol_WindowBg];
            style.Colors[ImGuiCol_TitleBgActive] = style.Colors[ImGuiCol_FrameBgActive];
            style.Colors[ImGuiCol_TitleBgCollapsed] = ToRGBA(0x8221252B);
            style.Colors[ImGuiCol_MenuBarBg] = style.Colors[ImGuiCol_ChildBg];
            style.Colors[ImGuiCol_ScrollbarBg] = style.Colors[ImGuiCol_PopupBg];
            style.Colors[ImGuiCol_ScrollbarGrab] = ToRGBA(0xFF3E4249);
            style.Colors[ImGuiCol_ScrollbarGrabHovered] = ToRGBA(0xFF484C52);
            style.Colors[ImGuiCol_ScrollbarGrabActive] = ToRGBA(0xFF54575D);
            style.Colors[ImGuiCol_CheckMark] = style.Colors[ImGuiCol_Text];
            style.Colors[ImGuiCol_SliderGrab] = ToRGBA(0xFF353941);
            style.Colors[ImGuiCol_SliderGrabActive] = ToRGBA(0xFF7A7A7A);
            style.Colors[ImGuiCol_Button] = style.Colors[ImGuiCol_SliderGrab];
            style.Colors[ImGuiCol_ButtonHovered] = style.Colors[ImGuiCol_FrameBgActive];
            style.Colors[ImGuiCol_ButtonActive] = style.Colors[ImGuiCol_ScrollbarGrabActive];
            style.Colors[ImGuiCol_Header] = style.Colors[ImGuiCol_ChildBg];
            style.Colors[ImGuiCol_HeaderHovered] = ToRGBA(0xFF353941);
            style.Colors[ImGuiCol_HeaderActive] = style.Colors[ImGuiCol_FrameBgActive];
            style.Colors[ImGuiCol_Separator] = style.Colors[ImGuiCol_FrameBgActive];
            style.Colors[ImGuiCol_SeparatorHovered] = ToRGBA(0xFF3E4452);
            style.Colors[ImGuiCol_SeparatorActive] = style.Colors[ImGuiCol_SeparatorHovered];
            style.Colors[ImGuiCol_ResizeGrip] = style.Colors[ImGuiCol_Separator];
            style.Colors[ImGuiCol_ResizeGripHovered] = style.Colors[ImGuiCol_SeparatorHovered];
            style.Colors[ImGuiCol_ResizeGripActive] = style.Colors[ImGuiCol_SeparatorActive];
            style.Colors[ImGuiCol_InputTextCursor] = ToRGBA(0xFF528BFF);
            style.Colors[ImGuiCol_TabHovered] = style.Colors[ImGuiCol_HeaderHovered];
            style.Colors[ImGuiCol_Tab] = style.Colors[ImGuiCol_FrameBgActive];
            style.Colors[ImGuiCol_TabSelected] = style.Colors[ImGuiCol_HeaderHovered];
            style.Colors[ImGuiCol_TabSelectedOverline] = style.Colors[ImGuiCol_HeaderActive];
            style.Colors[ImGuiCol_TabDimmed] = Lerp(style.Colors[ImGuiCol_Tab], style.Colors[ImGuiCol_TitleBg], 0.80f);
            style.Colors[ImGuiCol_TabDimmedSelected] = Lerp(style.Colors[ImGuiCol_TabSelected], style.Colors[ImGuiCol_TitleBg], 0.40f);
            style.Colors[ImGuiCol_TabDimmedSelectedOverline] = ImVec4{ 0.50f, 0.50f, 0.50f, 0.00f };
            style.Colors[ImGuiCol_DockingPreview] = style.Colors[ImGuiCol_ChildBg];
            style.Colors[ImGuiCol_DockingEmptyBg] = style.Colors[ImGuiCol_WindowBg];
            style.Colors[ImGuiCol_PlotLines] = ImVec4{ 0.61f, 0.61f, 0.61f, 1.00f };
            style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4{ 1.00f, 0.43f, 0.35f, 1.00f };
            style.Colors[ImGuiCol_PlotHistogram] = ImVec4{ 0.90f, 0.70f, 0.00f, 1.00f };
            style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4{ 1.00f, 0.60f, 0.00f, 1.00f };
            style.Colors[ImGuiCol_TableHeaderBg] = style.Colors[ImGuiCol_ChildBg];
            style.Colors[ImGuiCol_TableBorderStrong] = style.Colors[ImGuiCol_SliderGrab];
            style.Colors[ImGuiCol_TableBorderLight] = style.Colors[ImGuiCol_FrameBgActive];
            style.Colors[ImGuiCol_TableRowBg] = ImVec4{ 0.00f, 0.00f, 0.00f, 0.00f };
            style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4{ 1.00f, 1.00f, 1.00f, 0.06f };
            style.Colors[ImGuiCol_TextLink] = ToRGBA(0xFF3F94CE);
            style.Colors[ImGuiCol_TextSelectedBg] = ToRGBA(0xFF243140);
            style.Colors[ImGuiCol_TreeLines] = style.Colors[ImGuiCol_Text];
            style.Colors[ImGuiCol_DragDropTarget] = style.Colors[ImGuiCol_Text];
            style.Colors[ImGuiCol_NavCursor] = style.Colors[ImGuiCol_TextLink];
            style.Colors[ImGuiCol_NavWindowingHighlight] = style.Colors[ImGuiCol_Text];
            style.Colors[ImGuiCol_NavWindowingDimBg] = ImVec4{ 0.80f, 0.80f, 0.80f, 0.20f };
            style.Colors[ImGuiCol_ModalWindowDimBg] = ToRGBA(0xC821252B);
        },

        // "Mocha" theme
        []() {
            ImGuiStyle& style = ImGui::GetStyle();

            // Catppuccin Mocha Palette
            // --------------------------------------------------------
            const ImVec4 base       = ImVec4(0.117f, 0.117f, 0.172f, 1.0f); // #1e1e2e
            const ImVec4 mantle     = ImVec4(0.109f, 0.109f, 0.156f, 1.0f); // #181825
            const ImVec4 surface0   = ImVec4(0.200f, 0.207f, 0.286f, 1.0f); // #313244
            const ImVec4 surface1   = ImVec4(0.247f, 0.254f, 0.337f, 1.0f); // #3f4056
            const ImVec4 surface2   = ImVec4(0.290f, 0.301f, 0.388f, 1.0f); // #4a4d63
            const ImVec4 overlay0   = ImVec4(0.396f, 0.403f, 0.486f, 1.0f); // #65677c
            const ImVec4 overlay2   = ImVec4(0.576f, 0.584f, 0.654f, 1.0f); // #9399b2
            const ImVec4 text       = ImVec4(0.803f, 0.815f, 0.878f, 1.0f); // #cdd6f4
            const ImVec4 subtext0   = ImVec4(0.639f, 0.658f, 0.764f, 1.0f); // #a3a8c3
            const ImVec4 mauve      = ImVec4(0.796f, 0.698f, 0.972f, 1.0f); // #cba6f7
            const ImVec4 peach      = ImVec4(0.980f, 0.709f, 0.572f, 1.0f); // #fab387
            const ImVec4 yellow     = ImVec4(0.980f, 0.913f, 0.596f, 1.0f); // #f9e2af
            const ImVec4 green      = ImVec4(0.650f, 0.890f, 0.631f, 1.0f); // #a6e3a1
            const ImVec4 teal       = ImVec4(0.580f, 0.886f, 0.819f, 1.0f); // #94e2d5
            const ImVec4 sapphire   = ImVec4(0.458f, 0.784f, 0.878f, 1.0f); // #74c7ec
            const ImVec4 blue       = ImVec4(0.533f, 0.698f, 0.976f, 1.0f); // #89b4fa
            const ImVec4 lavender   = ImVec4(0.709f, 0.764f, 0.980f, 1.0f); // #b4befe

            // Main window and backgrounds
            style.Colors[ImGuiCol_WindowBg]             = base;
            style.Colors[ImGuiCol_ChildBg]              = base;
            style.Colors[ImGuiCol_PopupBg]              = surface0;
            style.Colors[ImGuiCol_Border]               = surface1;
            style.Colors[ImGuiCol_BorderShadow]         = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_FrameBg]              = surface0;
            style.Colors[ImGuiCol_FrameBgHovered]       = surface1;
            style.Colors[ImGuiCol_FrameBgActive]        = surface2;
            style.Colors[ImGuiCol_TitleBg]              = mantle;
            style.Colors[ImGuiCol_TitleBgActive]        = surface0;
            style.Colors[ImGuiCol_TitleBgCollapsed]     = mantle;
            style.Colors[ImGuiCol_MenuBarBg]            = mantle;
            style.Colors[ImGuiCol_ScrollbarBg]          = surface0;
            style.Colors[ImGuiCol_ScrollbarGrab]        = surface2;
            style.Colors[ImGuiCol_ScrollbarGrabHovered] = overlay0;
            style.Colors[ImGuiCol_ScrollbarGrabActive]  = overlay2;
            style.Colors[ImGuiCol_CheckMark]            = green;
            style.Colors[ImGuiCol_SliderGrab]           = sapphire;
            style.Colors[ImGuiCol_SliderGrabActive]     = blue;
            style.Colors[ImGuiCol_Button]               = surface0;
            style.Colors[ImGuiCol_ButtonHovered]        = surface1;
            style.Colors[ImGuiCol_ButtonActive]         = surface2;
            style.Colors[ImGuiCol_Header]               = surface0;
            style.Colors[ImGuiCol_HeaderHovered]        = surface1;
            style.Colors[ImGuiCol_HeaderActive]         = surface2;
            style.Colors[ImGuiCol_Separator]            = surface1;
            style.Colors[ImGuiCol_SeparatorHovered]     = mauve;
            style.Colors[ImGuiCol_SeparatorActive]      = mauve;
            style.Colors[ImGuiCol_ResizeGrip]           = surface2;
            style.Colors[ImGuiCol_ResizeGripHovered]    = mauve;
            style.Colors[ImGuiCol_ResizeGripActive]     = mauve;
            style.Colors[ImGuiCol_Tab]                  = surface0;
            style.Colors[ImGuiCol_TabHovered]           = surface2;
            style.Colors[ImGuiCol_TabActive]            = surface1;
            style.Colors[ImGuiCol_TabUnfocused]         = surface0;
            style.Colors[ImGuiCol_TabUnfocusedActive]   = surface1;
            style.Colors[ImGuiCol_DockingPreview]       = sapphire;
            style.Colors[ImGuiCol_DockingEmptyBg]       = base;
            style.Colors[ImGuiCol_PlotLines]            = blue;
            style.Colors[ImGuiCol_PlotLinesHovered]     = peach;
            style.Colors[ImGuiCol_PlotHistogram]        = teal;
            style.Colors[ImGuiCol_PlotHistogramHovered] = green;
            style.Colors[ImGuiCol_TableHeaderBg]        = surface0;
            style.Colors[ImGuiCol_TableBorderStrong]    = surface1;
            style.Colors[ImGuiCol_TableBorderLight]     = surface0;
            style.Colors[ImGuiCol_TableRowBg]           = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
            style.Colors[ImGuiCol_TableRowBgAlt]        = ImVec4(1.0f, 1.0f, 1.0f, 0.06f);
            style.Colors[ImGuiCol_TextSelectedBg]       = surface2;
            style.Colors[ImGuiCol_DragDropTarget]       = yellow;
            style.Colors[ImGuiCol_NavHighlight]         = lavender;
            style.Colors[ImGuiCol_NavWindowingHighlight]= ImVec4(1.0f, 1.0f, 1.0f, 0.7f);
            style.Colors[ImGuiCol_NavWindowingDimBg]    = ImVec4(0.8f, 0.8f, 0.8f, 0.2f);
            style.Colors[ImGuiCol_ModalWindowDimBg]     = ImVec4(0.0f, 0.0f, 0.0f, 0.35f);
            style.Colors[ImGuiCol_Text]                 = text;
            style.Colors[ImGuiCol_TextDisabled]         = subtext0;
        },

        // "Paper & Ink" theme
        []() {
            ImGuiStyle& style = ImGui::GetStyle();
            
            style.Colors[ImGuiCol_Text] = ImVec4(0.12f, 0.12f, 0.12f, 1.00f);
            style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.55f, 0.55f, 0.55f, 1.00f);
            style.Colors[ImGuiCol_WindowBg] = ImVec4(0.96f, 0.96f, 0.94f, 1.00f);
            style.Colors[ImGuiCol_ChildBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.03f);
            style.Colors[ImGuiCol_PopupBg] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
            style.Colors[ImGuiCol_Border] = ImVec4(0.75f, 0.75f, 0.72f, 1.00f);
            style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
            style.Colors[ImGuiCol_Separator] = ImVec4(0.80f, 0.80f, 0.78f, 1.00f);
            style.Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.17f, 0.34f, 0.59f, 0.78f);
            style.Colors[ImGuiCol_SeparatorActive] = ImVec4(0.17f, 0.34f, 0.59f, 1.00f);
            style.Colors[ImGuiCol_FrameBg] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
            style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.90f, 0.92f, 0.95f, 1.00f);
            style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.85f, 0.88f, 0.92f, 1.00f);
            style.Colors[ImGuiCol_TitleBg] = ImVec4(0.92f, 0.92f, 0.90f, 1.00f);
            style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.88f, 0.88f, 0.86f, 1.00f);
            style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.92f, 0.92f, 0.90f, 0.75f);
            style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.92f, 0.92f, 0.90f, 1.00f);
            style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.96f, 0.96f, 0.94f, 1.00f);
            style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.80f, 0.80f, 0.78f, 1.00f);
            style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.70f, 0.70f, 0.68f, 1.00f);
            style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.60f, 0.60f, 0.58f, 1.00f);
            style.Colors[ImGuiCol_CheckMark] = ImVec4(0.17f, 0.34f, 0.59f, 1.00f);
            style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.17f, 0.34f, 0.59f, 0.70f);
            style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.17f, 0.34f, 0.59f, 1.00f);
            style.Colors[ImGuiCol_Button] = ImVec4(0.17f, 0.34f, 0.59f, 0.08f);
            style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.17f, 0.34f, 0.59f, 0.20f);
            style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.17f, 0.34f, 0.59f, 0.35f);
            style.Colors[ImGuiCol_Header] = ImVec4(0.17f, 0.34f, 0.59f, 0.12f);
            style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.17f, 0.34f, 0.59f, 0.25f);
            style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.17f, 0.34f, 0.59f, 0.40f);
            style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(0.90f, 0.90f, 0.88f, 1.00f);
            style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(0.75f, 0.75f, 0.72f, 1.00f);
            style.Colors[ImGuiCol_TableBorderLight] = ImVec4(0.85f, 0.85f, 0.82f, 1.00f);
            style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(0.00f, 0.00f, 0.00f, 0.03f);
            style.Colors[ImGuiCol_Tab] = ImVec4(0.92f, 0.92f, 0.90f, 1.00f);
            style.Colors[ImGuiCol_TabHovered] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
            style.Colors[ImGuiCol_TabActive] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
            style.Colors[ImGuiCol_TabUnfocused] = ImVec4(0.92f, 0.92f, 0.90f, 1.00f);
            style.Colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.96f, 0.96f, 0.94f, 1.00f);
            style.Colors[ImGuiCol_PlotLines] = ImVec4(0.17f, 0.34f, 0.59f, 1.00f);
            style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.17f, 0.34f, 0.59f, 1.00f);
            style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.17f, 0.34f, 0.59f, 0.25f);
            style.Colors[ImGuiCol_DragDropTarget] = ImVec4(0.17f, 0.34f, 0.59f, 0.90f);
            style.Colors[ImGuiCol_NavHighlight] = ImVec4(0.17f, 0.34f, 0.59f, 1.00f);
            style.Colors[ImGuiCol_DockingPreview] = ImVec4(0.17f, 0.34f, 0.59f, 0.40f);
            style.Colors[ImGuiCol_DockingEmptyBg] = ImVec4(0.96f, 0.96f, 0.94f, 1.00f);
        },

    };


    void setTheme(EditorTheme theme) {

        // get the index of the theme.
        u32 idx = (u32)theme;

        // check if the theme is in range.
        MK_ASSERT((0 <= idx && idx <= (sizeof(themeFunctions) / sizeof(ThemeFunc))), "Themes", "invalid theme!!!");

        // call the appropriate theme function.
        themeFunctions[idx]( );
    }

} // mk