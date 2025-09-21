#pragma once
#include <vector>
#include <string>
#include <memory>
#include <unordered_map>
#include <imgui.h>

struct ZoneLabel {
    std::string name;
    float x, y;           // World coordinates
    std::string color;    // Color name (white, yellow, cyan, etc.)
    std::string size;     // Size (small, medium, large)
    bool visible;
    
    ZoneLabel(const std::string& n, float px, float py, const std::string& c, const std::string& s) 
        : name(n), x(px), y(py), color(c), size(s), visible(true) {}
};

class ZoneLabelsRenderer {
public:
    ZoneLabelsRenderer();
    ~ZoneLabelsRenderer();
    
    bool Initialize();
    void LoadLabelsFromJson(const std::string& jsonPath);
    void Render(ImVec2 canvas_p0, ImVec2 canvas_sz, float zoom, float panX, float panY);
    
    // Visibility controls
    void SetLabelsVisible(bool visible);
    bool GetLabelsVisible() const;
    
private:
    std::vector<ZoneLabel> m_zoneLabels;
    bool m_labelsVisible;
    
    unsigned int GetLabelColor(const std::string& colorName);
    float GetFontSize(const std::string& sizeCategory, float zoomLevel);
};