#include "atomic_lab/ui/Theme.hpp"
#include <imgui.h>

namespace atomic_lab::ui {

void Theme::applyScientificDarkTheme() {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 8.0f;
    style.ChildRounding = 6.0f;
    style.FrameRounding = 5.0f;
    style.GrabRounding = 4.0f;
    style.PopupRounding = 6.0f;
    style.TabRounding = 6.0f;
    style.WindowBorderSize = 1.0f;
    style.FrameBorderSize = 1.0f;
    style.WindowPadding = ImVec2(12.0f, 10.0f);
    style.ItemSpacing = ImVec2(8.0f, 6.0f);

    ImVec4* colors = style.Colors;
    colors[ImGuiCol_WindowBg]         = ImVec4(0.055f, 0.075f, 0.110f, 0.94f);
    colors[ImGuiCol_ChildBg]          = ImVec4(0.075f, 0.100f, 0.145f, 0.85f);
    colors[ImGuiCol_PopupBg]          = ImVec4(0.065f, 0.088f, 0.130f, 0.96f);
    colors[ImGuiCol_Border]           = ImVec4(0.160f, 0.250f, 0.360f, 0.55f);
    colors[ImGuiCol_FrameBg]          = ImVec4(0.095f, 0.130f, 0.190f, 1.00f);
    colors[ImGuiCol_FrameBgHovered]   = ImVec4(0.140f, 0.210f, 0.310f, 1.00f);
    colors[ImGuiCol_FrameBgActive]    = ImVec4(0.160f, 0.270f, 0.400f, 1.00f);
    colors[ImGuiCol_TitleBg]          = ImVec4(0.045f, 0.060f, 0.090f, 1.00f);
    colors[ImGuiCol_TitleBgActive]    = ImVec4(0.070f, 0.110f, 0.170f, 1.00f);
    colors[ImGuiCol_Button]           = ImVec4(0.110f, 0.180f, 0.280f, 1.00f);
    colors[ImGuiCol_ButtonHovered]    = ImVec4(0.150f, 0.340f, 0.480f, 1.00f);
    colors[ImGuiCol_ButtonActive]     = ImVec4(0.120f, 0.560f, 0.720f, 1.00f);
    colors[ImGuiCol_Header]           = ImVec4(0.120f, 0.240f, 0.360f, 0.80f);
    colors[ImGuiCol_HeaderHovered]    = ImVec4(0.160f, 0.360f, 0.520f, 0.90f);
    colors[ImGuiCol_Tab]              = ImVec4(0.080f, 0.120f, 0.180f, 1.00f);
    colors[ImGuiCol_TabHovered]       = ImVec4(0.140f, 0.360f, 0.500f, 1.00f);
    colors[ImGuiCol_TabActive]        = ImVec4(0.120f, 0.460f, 0.620f, 1.00f);
    colors[ImGuiCol_Text]             = ImVec4(0.900f, 0.940f, 0.980f, 1.00f);
    colors[ImGuiCol_TextDisabled]     = ImVec4(0.500f, 0.580f, 0.680f, 1.00f);
}

} // namespace atomic_lab::ui
