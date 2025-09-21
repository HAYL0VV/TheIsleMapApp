#include "UIManager.h"
#include "MapRenderer.h"
#include "CoordinateSystem.h"
#include "ElementRenderer.h"
#include <imgui.h>
#include <iostream>

UIManager::UIManager() = default;
UIManager::~UIManager() = default;

bool UIManager::Initialize() {
    std::cout << "Initializing UIManager...\n";
    ApplyDarkTheme();
    SetupStyles();
    return true;
}

void UIManager::Render() {
    RenderMainMenu();
    RenderMapControls();
    RenderLayerControls();
    RenderMarkerControls();
    RenderCoordinateInput();
    RenderStatusBar();
}

void UIManager::ApplyDarkTheme() {
    ImGuiStyle& style = ImGui::GetStyle();
    
    // Dark theme colors
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_Text] = ImVec4(0.95f, 0.95f, 0.95f, 1.00f);
    colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
    colors[ImGuiCol_WindowBg] = ImVec4(0.12f, 0.12f, 0.12f, 0.94f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.15f, 0.15f, 0.15f, 0.94f);
    colors[ImGuiCol_Border] = ImVec4(0.30f, 0.30f, 0.30f, 0.50f);
    colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.20f, 0.21f, 0.22f, 0.54f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.40f, 0.40f, 0.40f, 0.40f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.18f, 0.18f, 0.18f, 0.67f);
    colors[ImGuiCol_TitleBg] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.00f, 0.00f, 0.00f, 0.51f);
    colors[ImGuiCol_MenuBarBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
    colors[ImGuiCol_ScrollbarBg] = ImVec4(0.02f, 0.02f, 0.02f, 0.53f);
    colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.31f, 0.31f, 0.31f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.41f, 0.41f, 0.41f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.51f, 0.51f, 0.51f, 1.00f);
    colors[ImGuiCol_CheckMark] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    colors[ImGuiCol_SliderGrab] = ImVec4(0.24f, 0.52f, 0.88f, 1.00f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    colors[ImGuiCol_Button] = ImVec4(0.26f, 0.59f, 0.98f, 0.40f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.06f, 0.53f, 0.98f, 1.00f);
    colors[ImGuiCol_Header] = ImVec4(0.26f, 0.59f, 0.98f, 0.31f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.26f, 0.59f, 0.98f, 0.80f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    colors[ImGuiCol_Separator] = ImVec4(0.43f, 0.43f, 0.50f, 0.50f);
    colors[ImGuiCol_SeparatorHovered] = ImVec4(0.10f, 0.40f, 0.75f, 0.78f);
    colors[ImGuiCol_SeparatorActive] = ImVec4(0.10f, 0.40f, 0.75f, 1.00f);
    colors[ImGuiCol_ResizeGrip] = ImVec4(0.26f, 0.59f, 0.98f, 0.20f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.26f, 0.59f, 0.98f, 0.67f);
    colors[ImGuiCol_ResizeGripActive] = ImVec4(0.26f, 0.59f, 0.98f, 0.95f);
    colors[ImGuiCol_Tab] = ImVec4(0.18f, 0.35f, 0.58f, 0.86f);
    colors[ImGuiCol_TabHovered] = ImVec4(0.26f, 0.59f, 0.98f, 0.80f);
    colors[ImGuiCol_TabActive] = ImVec4(0.20f, 0.41f, 0.68f, 1.00f);
    colors[ImGuiCol_TabUnfocused] = ImVec4(0.07f, 0.10f, 0.15f, 0.97f);
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.14f, 0.26f, 0.42f, 1.00f);
    colors[ImGuiCol_PlotLines] = ImVec4(0.61f, 0.61f, 0.61f, 1.00f);
    colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.00f, 0.43f, 0.35f, 1.00f);
    colors[ImGuiCol_PlotHistogram] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
    colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.60f, 0.00f, 1.00f);
    colors[ImGuiCol_TableHeaderBg] = ImVec4(0.19f, 0.19f, 0.20f, 1.00f);
    colors[ImGuiCol_TableBorderStrong] = ImVec4(0.31f, 0.31f, 0.35f, 1.00f);
    colors[ImGuiCol_TableBorderLight] = ImVec4(0.23f, 0.23f, 0.25f, 1.00f);
    colors[ImGuiCol_TableRowBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.00f, 1.00f, 1.00f, 0.06f);
    colors[ImGuiCol_TextSelectedBg] = ImVec4(0.26f, 0.59f, 0.98f, 0.35f);
    colors[ImGuiCol_DragDropTarget] = ImVec4(1.00f, 1.00f, 0.00f, 0.90f);
    colors[ImGuiCol_NavHighlight] = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.00f, 1.00f, 1.00f, 0.70f);
    colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.80f, 0.80f, 0.80f, 0.20f);
    colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.80f, 0.80f, 0.80f, 0.35f);
}

void UIManager::SetupStyles() {
    ImGuiStyle& style = ImGui::GetStyle();
    
    style.WindowRounding = 5.0f;
    style.FrameRounding = 3.0f;
    style.ScrollbarRounding = 2.0f;
    style.GrabRounding = 2.0f;
    style.TabRounding = 4.0f;
    
    style.WindowPadding = ImVec2(8, 8);
    style.FramePadding = ImVec2(5, 3);
    style.ItemSpacing = ImVec2(8, 4);
    style.ItemInnerSpacing = ImVec2(4, 4);
    
    style.WindowBorderSize = 1.0f;
    style.FrameBorderSize = 0.0f;
}

void UIManager::RenderMainMenu() {
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Load Map Image...")) {
                // TODO: File dialog for loading custom map
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit")) {
                // TODO: Exit application
            }
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("View")) {
            ImGui::Checkbox("Show Grid", &m_showGrid);
            ImGui::Checkbox("Show Coordinates", &m_showCoordinates);
            ImGui::Separator();
            if (ImGui::MenuItem("Toggle Overlay Mode", "Ctrl+O")) {
                m_overlayModeEnabled = !m_overlayModeEnabled;
                if (m_toggleOverlayCallback) {
                    m_toggleOverlayCallback(m_overlayModeEnabled);
                }
            }
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Help")) {
            if (ImGui::MenuItem("About")) {
                // TODO: About dialog
            }
            ImGui::EndMenu();
        }
        
        ImGui::EndMainMenuBar();
    }
}

void UIManager::RenderMapControls() {
    ImGui::SetNextWindowSize(ImVec2(250, 200), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(10, 400), ImGuiCond_FirstUseEver);
    
    if (ImGui::Begin("Map Controls", nullptr, ImGuiWindowFlags_NoCollapse)) {
        if (m_mapRenderer) {
            float zoom = m_mapRenderer->GetZoom();
            if (ImGui::SliderFloat("Zoom", &zoom, 0.1f, 5.0f)) {
                m_mapRenderer->SetZoom(zoom);
            }
            
            float panX, panY;
            m_mapRenderer->GetPan(panX, panY);
            
            if (ImGui::DragFloat("Pan X", &panX, 1.0f)) {
                m_mapRenderer->SetPan(panX, panY);
            }
            
            if (ImGui::DragFloat("Pan Y", &panY, 1.0f)) {
                m_mapRenderer->SetPan(panX, panY);
            }
            
            if (ImGui::Button("Reset View")) {
                m_mapRenderer->SetZoom(1.0f);
                m_mapRenderer->SetPan(0.0f, 0.0f);
            }
        }
    }
    ImGui::End();
}

void UIManager::RenderLayerControls() {
    ImGui::SetNextWindowSize(ImVec2(200, 250), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(10, 620), ImGuiCond_FirstUseEver);
    
    if (ImGui::Begin("Layer Controls", nullptr, ImGuiWindowFlags_NoCollapse)) {
        ImGui::Text("Map Layers:");
        ImGui::Separator();
        
        if (ImGui::Checkbox("Water", &m_showWaterLayer) && m_mapRenderer) {
            m_mapRenderer->SetLayerVisibility("water", m_showWaterLayer);
        }
        
        if (ImGui::Checkbox("Sanctuaries", &m_showSanctuariesLayer) && m_mapRenderer) {
            m_mapRenderer->SetLayerVisibility("sanctuaries", m_showSanctuariesLayer);
        }
        
        if (ImGui::Checkbox("Migration", &m_showMigrationLayer) && m_mapRenderer) {
            m_mapRenderer->SetLayerVisibility("migration", m_showMigrationLayer);
        }
        
        if (ImGui::Checkbox("Structures", &m_showStructuresLayer) && m_mapRenderer) {
            m_mapRenderer->SetLayerVisibility("structures", m_showStructuresLayer);
        }
        
        ImGui::Separator();
        ImGui::Text("Éléments Vulnona:");
        
        if (ImGui::Checkbox("Animaux terrestres", &m_showAnimalsLayer) && m_elementRenderer) {
            m_elementRenderer->SetCategoryVisibility("animals_terrestrial", m_showAnimalsLayer);
        }
        
        if (ImGui::Checkbox("Animaux aquatiques", &m_showAquaticLayer) && m_elementRenderer) {
            m_elementRenderer->SetCategoryVisibility("animals_aquatic", m_showAquaticLayer);
        }
        
        if (ImGui::Checkbox("Fruits", &m_showFruitsLayer) && m_elementRenderer) {
            m_elementRenderer->SetCategoryVisibility("fruits", m_showFruitsLayer);
        }
        
        if (ImGui::Checkbox("Noix", &m_showNutsLayer) && m_elementRenderer) {
            m_elementRenderer->SetCategoryVisibility("nuts", m_showNutsLayer);
        }
        
        if (ImGui::Checkbox("Végétables", &m_showVegetablesLayer) && m_elementRenderer) {
            m_elementRenderer->SetCategoryVisibility("vegetables", m_showVegetablesLayer);
        }
        
        if (ImGui::Checkbox("Fleurs", &m_showFlowersLayer) && m_elementRenderer) {
            m_elementRenderer->SetCategoryVisibility("flowers", m_showFlowersLayer);
        }
    }
    ImGui::End();
}

void UIManager::RenderMarkerControls() {
    ImGui::SetNextWindowSize(ImVec2(220, 180), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(270, 400), ImGuiCond_FirstUseEver);
    
    if (ImGui::Begin("Marker Controls", nullptr, ImGuiWindowFlags_NoCollapse)) {
        ImGui::Text("Markers:");
        ImGui::Separator();
        
        if (ImGui::Button("Clear Custom Markers") && m_mapRenderer) {
            m_mapRenderer->ClearCustomMarkers();
        }
        
        ImGui::Text("Clic droit: ajouter marqueur");
        ImGui::Text("Clic gauche + glisser: déplacer");
        ImGui::Text("Molette souris: zoomer/dézoomer");
        ImGui::Text("Zoom actuel: %.2fx", m_mapRenderer ? m_mapRenderer->GetZoom() : 1.0f);
    }
    ImGui::End();
}

void UIManager::RenderCoordinateInput() {
    ImGui::SetNextWindowSize(ImVec2(320, 220), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(500, 400), ImGuiCond_FirstUseEver);
    
    if (ImGui::Begin("Coordinate Input", nullptr, ImGuiWindowFlags_NoCollapse)) {
        // Coordinate source selection
        ImGui::Text("Source de coordonnées:");
        static int sourceSelection = 0; // 0=Manual, 1=Clipboard, 2=Memory, 3=OCR
        const char* sources[] = { "Manuel", "Presse-papier", "Mémoire", "OCR" };
        
        if (ImGui::Combo("##source", &sourceSelection, sources, IM_ARRAYSIZE(sources))) {
            if (m_coordinateSystem) {
                m_coordinateSystem->SetCoordinateSource(static_cast<CoordinateSystem::CoordinateSource>(sourceSelection));
            }
        }
        
        // Clipboard interval setting (only show when Clipboard is selected)
        if (sourceSelection == 1 && m_coordinateSystem) {
            ImGui::Spacing();
            static int clipboardInterval = 20;
            clipboardInterval = m_coordinateSystem->GetClipboardInterval();
            
            ImGui::Text("Intervalle de détection:");
            ImGui::SetNextItemWidth(200);
            if (ImGui::SliderInt("##interval", &clipboardInterval, 1, 120, "%d secondes")) {
                m_coordinateSystem->SetClipboardInterval(clipboardInterval);
            }
            
            // Quick preset buttons
            ImGui::Text("Raccourcis:");
            if (ImGui::Button("5s")) {
                clipboardInterval = 5;
                m_coordinateSystem->SetClipboardInterval(5);
            }
            ImGui::SameLine();
            if (ImGui::Button("10s")) {
                clipboardInterval = 10;
                m_coordinateSystem->SetClipboardInterval(10);
            }
            ImGui::SameLine();
            if (ImGui::Button("20s")) {
                clipboardInterval = 20;
                m_coordinateSystem->SetClipboardInterval(20);
            }
            ImGui::SameLine();
            if (ImGui::Button("60s")) {
                clipboardInterval = 60;
                m_coordinateSystem->SetClipboardInterval(60);
            }
        }
        
        ImGui::Separator();
        
        // Manual input (only show if Manual is selected)
        if (sourceSelection == 0) {
            ImGui::Text("Coordonnées manuelles:");
            ImGui::InputText("##coords", m_manualCoordinates, sizeof(m_manualCoordinates));
            ImGui::SameLine();
            
            if (ImGui::Button("Go") && m_coordinateSystem) {
                Coordinates coords;
                if (m_coordinateSystem->ParseCoordinates(m_manualCoordinates, coords)) {
                    m_coordinateSystem->SetManualCoordinates(coords);
                }
            }
        } else {
            // Auto-update status
            if (m_coordinateSystem) {
                bool isAutoRunning = m_coordinateSystem->IsAutoUpdateRunning();
                ImGui::Text("Détection automatique: %s", isAutoRunning ? "ACTIVE" : "INACTIVE");
                
                if (sourceSelection == 1) {
                    int interval = m_coordinateSystem->GetClipboardInterval();
                    ImGui::Text("Vérifie le presse-papier toutes les %ds", interval);
                    ImGui::Text("Copiez vos coords depuis The Isle (Tab)");
                }
            }
        }
        
        ImGui::Separator();
        ImGui::Text("Format: X: -123.45 Y: 678.90");
    }
    ImGui::End();
}

void UIManager::RenderStatusBar() {
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImVec2 work_area_pos = viewport->WorkPos;
    ImVec2 work_area_size = viewport->WorkSize;
    
    ImGui::SetNextWindowPos(ImVec2(work_area_pos.x, work_area_pos.y + work_area_size.y - 25));
    ImGui::SetNextWindowSize(ImVec2(work_area_size.x, 25));
    
    if (ImGui::Begin("StatusBar", nullptr, 
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | 
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | 
                     ImGuiWindowFlags_NoSavedSettings)) {
        
        ImGui::Text("The Isle Interactive Map");
        ImGui::SameLine(200);
        
        if (m_coordinateSystem) {
            const Coordinates& coords = m_coordinateSystem->GetCurrentCoordinates();
            if (coords.valid) {
                ImGui::Text("Player: X=%.1f Y=%.1f", coords.x, coords.y);
            } else {
                ImGui::Text("Player: No coordinates");
            }
        }
        
        ImGui::SameLine(450);
        ImGui::Text("Overlay: %s", m_overlayModeEnabled ? "ON" : "OFF");
    }
    ImGui::End();
}

void UIManager::Shutdown() {
    std::cout << "UIManager shutdown.\n";
}