#pragma once

#include <functional>
#include <string>

class MapRenderer;
class CoordinateSystem;
class ElementRenderer;

class UIManager {
public:
    UIManager();
    ~UIManager();
    
    bool Initialize();
    void Render();
    void Shutdown();
    
    // Event callbacks
    void SetToggleOverlayCallback(std::function<void(bool)> callback) { m_toggleOverlayCallback = callback; }
    void SetMapRenderer(MapRenderer* renderer) { m_mapRenderer = renderer; }
    void SetCoordinateSystem(CoordinateSystem* coordSystem) { m_coordinateSystem = coordSystem; }
    void SetElementRenderer(ElementRenderer* elementRenderer) { m_elementRenderer = elementRenderer; }
    
    // Theme and styling
    void ApplyDarkTheme();
    
    // UI State
    bool IsOverlayModeEnabled() const { return m_overlayModeEnabled; }
    
private:
    MapRenderer* m_mapRenderer = nullptr;
    CoordinateSystem* m_coordinateSystem = nullptr;
    ElementRenderer* m_elementRenderer = nullptr;
    
    std::function<void(bool)> m_toggleOverlayCallback;
    
    // UI State
    bool m_overlayModeEnabled = false;
    bool m_showGrid = true;
    bool m_showCoordinates = true;
    char m_manualCoordinates[128] = "";
    
    // Layer controls
    bool m_showWaterLayer = true;
    bool m_showSanctuariesLayer = true;
    bool m_showMigrationLayer = true;
    bool m_showStructuresLayer = true;
    bool m_showLabelsLayer = true;
    
    // Element layer controls
    bool m_showAnimalsLayer = true;
    bool m_showAquaticLayer = true;
    bool m_showFruitsLayer = true;
    bool m_showNutsLayer = true;
    bool m_showVegetablesLayer = true;
    bool m_showFlowersLayer = true;
    
    // Style
    void SetupStyles();
    void RenderMainMenu();
    void RenderMapControls();
    void RenderLayerControls();
    void RenderMarkerControls();
    void RenderCoordinateInput();
    void RenderStatusBar();
};