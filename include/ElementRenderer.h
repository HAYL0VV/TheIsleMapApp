#pragma once
#include <vector>
#include <string>
#include <memory>
#include <unordered_map>
#include <GL/gl.h>
#include <imgui.h>

struct Element {
    std::string name;
    float x, y;           // World coordinates
    std::string iconPath;
    GLuint textureId;
    bool visible;
    
    Element(const std::string& n, float px, float py, const std::string& icon) 
        : name(n), x(px), y(py), iconPath(icon), textureId(0), visible(true) {}
};

class ElementRenderer {
public:
    ElementRenderer();
    ~ElementRenderer();
    
    bool Initialize();
    void LoadElementsFromJson(const std::string& jsonPath);
    void Render(ImVec2 canvas_p0, ImVec2 canvas_sz, float zoom, float panX, float panY);
    
    // Category visibility controls
    void SetCategoryVisibility(const std::string& category, bool visible);
    bool GetCategoryVisibility(const std::string& category) const;
    
    // Element management
    const std::vector<Element>& GetElementsByCategory(const std::string& category) const;
    
private:
    std::unordered_map<std::string, std::vector<Element>> m_elementsByCategory;
    std::unordered_map<std::string, bool> m_categoryVisibility;
    std::unordered_map<std::string, GLuint> m_iconTextures;
    
    bool LoadTexture(const std::string& path, GLuint& textureId);
    void DrawElement(const Element& element, float screenX, float screenY, float iconSize);
    unsigned int GetElementColor(const std::string& iconPath, const std::string& category);
    
    static std::vector<Element> s_emptyVector;
};