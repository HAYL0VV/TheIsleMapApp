#pragma once

#include <vector>
#include <memory>
#include <string>

struct Texture {
    unsigned int id;
    int width;
    int height;
    int channels;
};

struct MapLayer {
    std::unique_ptr<Texture> texture;
    bool visible = true;
    float opacity = 1.0f;
    std::string name;
};

struct Marker {
    float x, y;
    int type; // 0 = player, 1 = custom, 2 = POI
    std::string label;
    float color[4] = {1.0f, 0.0f, 0.0f, 1.0f}; // RGBA
    bool visible = true;
};

class ElementRenderer;
class ZoneLabelsRenderer;

class MapRenderer {
public:
    MapRenderer();
    ~MapRenderer();
    
    bool Initialize();
    void Render(float windowWidth, float windowHeight);
    void Shutdown();
    
    // Set renderers for elements and zone labels
    void SetElementRenderer(ElementRenderer* renderer) { m_elementRenderer = renderer; }
    void SetZoneLabelsRenderer(ZoneLabelsRenderer* renderer) { m_zoneLabelsRenderer = renderer; }
    
    // Map management
    void LoadMapTexture(const std::string& filePath);
    void AddLayer(const std::string& name, const std::string& filePath);
    void SetLayerVisibility(const std::string& name, bool visible);
    void SetLayerOpacity(const std::string& name, float opacity);
    
    // Marker management
    void AddMarker(float x, float y, int type, const std::string& label);
    void UpdatePlayerPosition(float x, float y);
    void RemoveMarker(int index);
    void ClearCustomMarkers();
    
    // View control
    void SetZoom(float zoom) { m_zoom = zoom; }
    void SetPan(float x, float y) { m_panX = x; m_panY = y; }
    float GetZoom() const { return m_zoom; }
    void GetPan(float& x, float& y) const { x = m_panX; y = m_panY; }
    
    // Coordinate conversion
    void ScreenToWorld(float screenX, float screenY, float& worldX, float& worldY) const;
    void WorldToScreen(float worldX, float worldY, float& screenX, float& screenY) const;
    
private:
    std::unique_ptr<Texture> m_baseMapTexture;
    std::vector<MapLayer> m_layers;
    std::vector<Marker> m_markers;
    
    float m_zoom = 1.0f;
    float m_panX = 0.0f;
    float m_panY = 0.0f;
    
    // External renderers for overlays
    ElementRenderer* m_elementRenderer = nullptr;
    ZoneLabelsRenderer* m_zoneLabelsRenderer = nullptr;
    
    // The Isle coordinate system bounds (from islemaps.com)
    static constexpr float MAP_MIN_X = -3400.0f;
    static constexpr float MAP_MAX_X = 3500.0f;
    static constexpr float MAP_MIN_Y = -3400.0f;
    static constexpr float MAP_MAX_Y = 3500.0f;
    
    bool LoadTexture(const std::string& filePath, Texture& texture);
    void RenderTexture(const Texture& texture, float opacity = 1.0f);
    void RenderMarkers();
    void RenderGrid();
};