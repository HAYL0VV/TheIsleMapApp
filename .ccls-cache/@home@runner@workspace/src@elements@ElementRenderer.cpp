#include "ElementRenderer.h"
#include <imgui.h>
#include <iostream>
#include <fstream>
#include <cmath>
#include <json/json.h>

#include "../external/stb/stb_image.h"

std::vector<Element> ElementRenderer::s_emptyVector;

ElementRenderer::ElementRenderer() {
    // Initialize all categories as visible
    m_categoryVisibility["animals_terrestrial"] = true;
    m_categoryVisibility["animals_aquatic"] = true;
    m_categoryVisibility["fruits"] = true;
    m_categoryVisibility["nuts"] = true;
    m_categoryVisibility["vegetables"] = true;
    m_categoryVisibility["flowers"] = true;
}

ElementRenderer::~ElementRenderer() {
    // In colored circle mode, we don't create actual OpenGL textures
    // So no cleanup needed to avoid deleting non-owned texture IDs
}

bool ElementRenderer::Initialize() {
    std::cout << "Initializing ElementRenderer...\\n";
    return true;
}

void ElementRenderer::LoadElementsFromJson(const std::string& jsonPath) {
    std::cout << "Loading elements from: " << jsonPath << "\\n";
    
    std::ifstream file(jsonPath);
    if (!file.is_open()) {
        std::cerr << "Failed to open elements file: " << jsonPath << "\\n";
        return;
    }
    
    Json::Value root;
    file >> root;
    
    // Clear existing elements
    m_elementsByCategory.clear();
    
    // Load each category
    for (const auto& category : {"animals_terrestrial", "animals_aquatic", "fruits", "nuts", "vegetables", "flowers"}) {
        if (root.isMember(category)) {
            const Json::Value& categoryData = root[category];
            std::vector<Element> elements;
            
            for (const auto& item : categoryData) {
                std::string name = item["name"].asString();
                float x = static_cast<float>(item["x"].asDouble());
                float y = static_cast<float>(item["y"].asDouble());
                std::string iconPath = "assets/icons/" + item["icon"].asString();
                
                Element element(name, x, y, iconPath);
                
                // Load texture for this element
                if (LoadTexture(iconPath, element.textureId)) {
                    elements.push_back(element);
                }
            }
            
            m_elementsByCategory[category] = std::move(elements);
            std::cout << "Loaded " << m_elementsByCategory[category].size() << " elements for category: " << category << "\\n";
        }
    }
}

bool ElementRenderer::LoadTexture(const std::string& path, GLuint& textureId) {
    // For colored circle mode, we don't need OpenGL textures
    // Set textureId to 0 to indicate no actual texture is used
    textureId = 0;
    std::cout << "Registered colored icon for: " << path << " (no texture needed)\\n";
    return true;
}

void ElementRenderer::Render(float mapWidth, float mapHeight, float zoomLevel, float offsetX, float offsetY) {
    // Get ImGui draw list for rendering
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    if (!drawList) return;
    
    ImVec2 windowPos = ImGui::GetWindowPos();
    ImVec2 windowSize = ImGui::GetWindowSize();
    
    // Icon size based on zoom level
    float iconSize = 16.0f * zoomLevel;
    iconSize = std::max(8.0f, std::min(iconSize, 64.0f));
    
    // Render each visible category
    for (const auto& categoryPair : m_elementsByCategory) {
        const std::string& category = categoryPair.first;
        const std::vector<Element>& elements = categoryPair.second;
        
        if (!GetCategoryVisibility(category)) continue;
        
        for (const Element& element : elements) {
            if (!element.visible) continue; // No texture check needed for colored circles
            
            // Convert world coordinates to screen coordinates
            float screenX = windowPos.x + (element.x + offsetX) * zoomLevel + windowSize.x * 0.5f;
            float screenY = windowPos.y + (element.y + offsetY) * zoomLevel + windowSize.y * 0.5f;
            
            // Check if icon is visible on screen
            if (screenX < windowPos.x - iconSize || screenX > windowPos.x + windowSize.x + iconSize ||
                screenY < windowPos.y - iconSize || screenY > windowPos.y + windowSize.y + iconSize) {
                continue;
            }
            
            // Get color based on element category and type
            unsigned int color = GetElementColor(element.iconPath, category);
            
            // Draw colored circle instead of texture
            ImVec2 center(screenX, screenY);
            float radius = iconSize * 0.4f;
            drawList->AddCircleFilled(center, radius, color);
            drawList->AddCircle(center, radius, IM_COL32(0, 0, 0, 255), 0, 2.0f); // Black border
            
            // Add tooltip on hover (if close enough to mouse)
            ImVec2 mousePos = ImGui::GetMousePos();
            float distance = sqrt(pow(mousePos.x - screenX, 2) + pow(mousePos.y - screenY, 2));
            if (distance < iconSize && ImGui::IsWindowHovered()) {
                ImGui::SetTooltip("%s\\nX: %.0f, Y: %.0f", element.name.c_str(), element.x, element.y);
            }
        }
    }
}

void ElementRenderer::SetCategoryVisibility(const std::string& category, bool visible) {
    m_categoryVisibility[category] = visible;
}

bool ElementRenderer::GetCategoryVisibility(const std::string& category) const {
    auto it = m_categoryVisibility.find(category);
    return (it != m_categoryVisibility.end()) ? it->second : false;
}

const std::vector<Element>& ElementRenderer::GetElementsByCategory(const std::string& category) const {
    auto it = m_elementsByCategory.find(category);
    return (it != m_elementsByCategory.end()) ? it->second : s_emptyVector;
}

unsigned int ElementRenderer::GetElementColor(const std::string& iconPath, const std::string& category) {
    // Define colors for different categories and types
    // Using ImGui color format: IM_COL32(r, g, b, a)
    
    if (category == "animals_terrestrial") {
        if (iconPath.find("deer") != std::string::npos) return IM_COL32(139, 69, 19, 255);    // Brown
        if (iconPath.find("boar") != std::string::npos) return IM_COL32(101, 67, 33, 255);   // Dark brown
        if (iconPath.find("rabbit") != std::string::npos) return IM_COL32(160, 160, 160, 255); // Gray
        if (iconPath.find("fox") != std::string::npos) return IM_COL32(255, 140, 0, 255);     // Orange
        return IM_COL32(139, 69, 19, 255); // Default terrestrial brown
    }
    else if (category == "animals_aquatic") {
        if (iconPath.find("fish") != std::string::npos) return IM_COL32(30, 144, 255, 255);   // Blue
        if (iconPath.find("turtle") != std::string::npos) return IM_COL32(34, 139, 34, 255); // Green
        if (iconPath.find("frog") != std::string::npos) return IM_COL32(50, 205, 50, 255);   // Lime green
        return IM_COL32(30, 144, 255, 255); // Default aquatic blue
    }
    else if (category == "fruits") {
        if (iconPath.find("apple") != std::string::npos) return IM_COL32(220, 20, 60, 255);   // Red
        if (iconPath.find("berry") != std::string::npos) return IM_COL32(138, 43, 226, 255); // Purple
        if (iconPath.find("orange") != std::string::npos) return IM_COL32(255, 165, 0, 255); // Orange
        return IM_COL32(220, 20, 60, 255); // Default fruit red
    }
    else if (category == "nuts") {
        if (iconPath.find("acorn") != std::string::npos) return IM_COL32(210, 180, 140, 255); // Tan
        if (iconPath.find("walnut") != std::string::npos) return IM_COL32(139, 115, 85, 255); // Saddle brown
        return IM_COL32(210, 180, 140, 255); // Default nut tan
    }
    else if (category == "vegetables") {
        if (iconPath.find("mushroom") != std::string::npos) return IM_COL32(255, 228, 196, 255); // Bisque
        if (iconPath.find("root") != std::string::npos) return IM_COL32(160, 82, 45, 255);     // Saddle brown
        return IM_COL32(255, 228, 196, 255); // Default vegetable bisque
    }
    else if (category == "flowers") {
        if (iconPath.find("rose") != std::string::npos) return IM_COL32(255, 20, 147, 255);   // Deep pink
        if (iconPath.find("lily") != std::string::npos) return IM_COL32(255, 255, 255, 255);  // White
        return IM_COL32(255, 20, 147, 255); // Default flower pink
    }
    
    return IM_COL32(255, 255, 255, 255); // Default white
}