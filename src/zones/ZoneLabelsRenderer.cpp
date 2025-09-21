#include "ZoneLabels.h"
#include <imgui.h>
#include <iostream>
#include <fstream>
#include <json/json.h>

ZoneLabelsRenderer::ZoneLabelsRenderer() : m_labelsVisible(true) {
}

ZoneLabelsRenderer::~ZoneLabelsRenderer() {
}

bool ZoneLabelsRenderer::Initialize() {
    std::cout << "Initializing ZoneLabelsRenderer...\\n";
    return true;
}

void ZoneLabelsRenderer::LoadLabelsFromJson(const std::string& jsonPath) {
    std::cout << "Loading zone labels from: " << jsonPath << "\\n";
    
    std::ifstream file(jsonPath);
    if (!file.is_open()) {
        std::cerr << "Failed to open zone labels file: " << jsonPath << "\\n";
        return;
    }
    
    Json::Value root;
    file >> root;
    
    // Clear existing labels
    m_zoneLabels.clear();
    
    // Load all zone labels
    const Json::Value& zones = root["zones"];
    for (const auto& zone : zones) {
        std::string name = zone["name"].asString();
        float x = static_cast<float>(zone["x"].asDouble());
        float y = static_cast<float>(zone["y"].asDouble());
        std::string color = zone["color"].asString();
        std::string size = zone["size"].asString();
        
        ZoneLabel label(name, x, y, color, size);
        m_zoneLabels.push_back(label);
    }
    
    std::cout << "Loaded " << m_zoneLabels.size() << " zone labels\\n";
}

void ZoneLabelsRenderer::Render(ImVec2 canvas_p0, ImVec2 canvas_sz, float zoom, float panX, float panY) {
    if (!m_labelsVisible) return;
    
    // Get ImGui draw list for rendering
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    if (!drawList) return;
    
    // Canvas bounds for culling
    ImVec2 canvas_p1 = ImVec2(canvas_p0.x + canvas_sz.x, canvas_p0.y + canvas_sz.y);
    
    // Render each visible label
    for (const ZoneLabel& label : m_zoneLabels) {
        if (!label.visible) continue;
        
        // Convert world coordinates to screen coordinates using MapRenderer's transform
        // screen = canvas_p0 + pan + world_pos * zoom
        float screenX = canvas_p0.x + panX + label.x * zoom;
        float screenY = canvas_p0.y + panY + label.y * zoom;
        
        // Get label color and font size
        unsigned int color = GetLabelColor(label.color);
        float fontSize = GetFontSize(label.size, zoom);
        ImFont* font = ImGui::GetFont();
        
        // Check if label is visible within canvas bounds
        ImVec2 scaledTextSize = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, label.name.c_str());
        if (screenX < canvas_p0.x - scaledTextSize.x || screenX > canvas_p1.x + scaledTextSize.x ||
            screenY < canvas_p0.y - scaledTextSize.y || screenY > canvas_p1.y + scaledTextSize.y) {
            continue;
        }
        
        // Center text position
        ImVec2 textPos(screenX - scaledTextSize.x * 0.5f, screenY - scaledTextSize.y * 0.5f);
        
        // Draw black outline using proper font and size
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (dx != 0 || dy != 0) {
                    ImVec2 outlinePos(textPos.x + dx, textPos.y + dy);
                    drawList->AddText(font, fontSize, outlinePos, IM_COL32(0, 0, 0, 255), label.name.c_str());
                }
            }
        }
        
        // Draw main text with proper font and size
        drawList->AddText(font, fontSize, textPos, color, label.name.c_str());
    }
}

void ZoneLabelsRenderer::SetLabelsVisible(bool visible) {
    m_labelsVisible = visible;
}

bool ZoneLabelsRenderer::GetLabelsVisible() const {
    return m_labelsVisible;
}

unsigned int ZoneLabelsRenderer::GetLabelColor(const std::string& colorName) {
    if (colorName == "white") return IM_COL32(255, 255, 255, 255);
    if (colorName == "yellow") return IM_COL32(255, 255, 0, 255);
    if (colorName == "cyan") return IM_COL32(0, 255, 255, 255);
    if (colorName == "red") return IM_COL32(255, 0, 0, 255);
    if (colorName == "green") return IM_COL32(0, 255, 0, 255);
    if (colorName == "blue") return IM_COL32(100, 150, 255, 255);
    return IM_COL32(255, 255, 255, 255); // Default white
}

float ZoneLabelsRenderer::GetFontSize(const std::string& sizeCategory, float zoomLevel) {
    float baseSize = 14.0f;
    
    if (sizeCategory == "small") baseSize = 12.0f;
    else if (sizeCategory == "medium") baseSize = 16.0f;
    else if (sizeCategory == "large") baseSize = 20.0f;
    
    // Scale with zoom but keep readable
    float scaledSize = baseSize * std::max(0.5f, std::min(zoomLevel, 2.0f));
    return std::max(10.0f, scaledSize);
}