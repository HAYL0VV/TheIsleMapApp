#include "ElementRenderer.h"
#include <imgui.h>
#include <iostream>
#include <fstream>
#include <json/json.h>

#define STB_IMAGE_IMPLEMENTATION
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
    // Clean up textures
    for (auto& pair : m_iconTextures) {
        if (pair.second != 0) {
            glDeleteTextures(1, &pair.second);
        }
    }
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
    // Check if texture is already loaded
    auto it = m_iconTextures.find(path);
    if (it != m_iconTextures.end()) {
        textureId = it->second;
        return true;
    }
    
    int width, height, channels;
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 0);
    if (!data) {
        std::cerr << "Failed to load texture: " << path << "\\n";
        return false;
    }
    
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);
    
    GLenum format = (channels == 4) ? GL_RGBA : GL_RGB;
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    
    stbi_image_free(data);
    
    // Cache the texture
    m_iconTextures[path] = textureId;
    
    std::cout << "Texture loaded successfully: " << path << " (ID: " << textureId << ")\\n";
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
            if (!element.visible || element.textureId == 0) continue;
            
            // Convert world coordinates to screen coordinates
            float screenX = windowPos.x + (element.x + offsetX) * zoomLevel + windowSize.x * 0.5f;
            float screenY = windowPos.y + (element.y + offsetY) * zoomLevel + windowSize.y * 0.5f;
            
            // Check if icon is visible on screen
            if (screenX < windowPos.x - iconSize || screenX > windowPos.x + windowSize.x + iconSize ||
                screenY < windowPos.y - iconSize || screenY > windowPos.y + windowSize.y + iconSize) {
                continue;
            }
            
            // Draw the icon
            ImVec2 iconPos(screenX - iconSize * 0.5f, screenY - iconSize * 0.5f);
            ImVec2 iconEnd(screenX + iconSize * 0.5f, screenY + iconSize * 0.5f);
            
            drawList->AddImage(static_cast<ImTextureID>(element.textureId), 
                             iconPos, iconEnd, ImVec2(0, 0), ImVec2(1, 1));
            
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