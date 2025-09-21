#include "MapRenderer.h"
#include "ElementRenderer.h"
#include "ZoneLabels.h"
#include <imgui.h>
#include <GLFW/glfw3.h>
#include <GL/gl.h>
#include <iostream>
#include <algorithm>

#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

MapRenderer::MapRenderer() {
    // Initialize with default player marker at center
    AddMarker(0.0f, 0.0f, 0, "Player");
}

MapRenderer::~MapRenderer() = default;

bool MapRenderer::Initialize() {
    std::cout << "Initializing MapRenderer...\n";
    return true;
}

void MapRenderer::Render(float windowWidth, float windowHeight) {
    // Create main map window
    ImGui::SetNextWindowSize(ImVec2(windowWidth * 0.75f, windowHeight * 0.8f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
    
    if (ImGui::Begin("The Isle - Gateway Map", nullptr, 
                     ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_MenuBar)) {
        
        // Menu bar
        if (ImGui::BeginMenuBar()) {
            if (ImGui::BeginMenu("View")) {
                ImGui::SliderFloat("Zoom", &m_zoom, 0.1f, 5.0f);
                ImGui::Separator();
                ImGui::Text("Pan: X=%.1f, Y=%.1f", m_panX, m_panY);
                if (ImGui::Button("Reset View")) {
                    m_zoom = 1.0f;
                    m_panX = m_panY = 0.0f;
                }
                ImGui::EndMenu();
            }
            ImGui::EndMenuBar();
        }
        
        ImVec2 canvas_p0 = ImGui::GetCursorScreenPos();
        ImVec2 canvas_sz = ImGui::GetContentRegionAvail();
        
        if (canvas_sz.x < 50.0f) canvas_sz.x = 50.0f;
        if (canvas_sz.y < 50.0f) canvas_sz.y = 50.0f;
        
        ImVec2 canvas_p1 = ImVec2(canvas_p0.x + canvas_sz.x, canvas_p0.y + canvas_sz.y);
        
        // Draw the map
        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        
        // Background
        draw_list->AddRectFilled(canvas_p0, canvas_p1, IM_COL32(20, 25, 30, 255));
        
        // Render map texture
        if (m_baseMapTexture && m_baseMapTexture->id > 0) {
            // Calculate map display area with zoom and pan
            float map_w = canvas_sz.x * m_zoom;
            float map_h = canvas_sz.y * m_zoom;
            ImVec2 map_p0 = ImVec2(canvas_p0.x + m_panX, canvas_p0.y + m_panY);
            ImVec2 map_p1 = ImVec2(map_p0.x + map_w, map_p0.y + map_h);
            
            // Render base map texture
            ImTextureID texID = (ImTextureID)(uint64_t)m_baseMapTexture->id;
            draw_list->AddImage(texID, map_p0, map_p1);
            
            // Render layers on top
            for (const auto& layer : m_layers) {
                if (layer.visible && layer.texture && layer.texture->id > 0) {
                    ImU32 tint = IM_COL32(255, 255, 255, static_cast<int>(layer.opacity * 255));
                    ImTextureID layerTexID = (ImTextureID)(uint64_t)layer.texture->id;
                    draw_list->AddImage(layerTexID, map_p0, map_p1, ImVec2(0, 0), ImVec2(1, 1), tint);
                }
            }
        } else {
            // Fallback when no texture is loaded
            ImVec2 map_p0 = ImVec2(canvas_p0.x + m_panX, canvas_p0.y + m_panY);
            ImVec2 map_p1 = ImVec2(map_p0.x + canvas_sz.x * m_zoom, map_p0.y + canvas_sz.y * m_zoom);
            draw_list->AddRect(map_p0, map_p1, IM_COL32(100, 100, 100, 255), 0.0f, 0, 2.0f);
            draw_list->AddText(ImVec2(map_p0.x + 10, map_p0.y + 10), IM_COL32(255, 255, 255, 255), "Gateway Map (Loading...)");
        }
        
        RenderGrid();
        RenderMarkers();
        
        // Handle mouse interaction
        ImGuiIO& io = ImGui::GetIO();
        
        // Create an invisible button covering the entire canvas for interaction
        ImGui::SetCursorScreenPos(canvas_p0);
        ImGui::InvisibleButton("map_interaction", canvas_sz);
        
        bool isHovered = ImGui::IsItemHovered();
        bool isActive = ImGui::IsItemActive();
        
        if (isHovered) {
            // Zoom with mouse wheel
            if (io.MouseWheel != 0.0f) {
                float zoom_delta = io.MouseWheel * 0.15f; // Increased sensitivity
                float old_zoom = m_zoom;
                m_zoom += zoom_delta;
                if (m_zoom < 0.1f) m_zoom = 0.1f;
                if (m_zoom > 10.0f) m_zoom = 10.0f; // Increased max zoom
                
                // Zoom towards mouse position
                if (m_zoom != old_zoom) {
                    ImVec2 mouse_pos = ImVec2(io.MousePos.x - canvas_p0.x, io.MousePos.y - canvas_p0.y);
                    float zoom_ratio = m_zoom / old_zoom;
                    m_panX = (m_panX - mouse_pos.x) * zoom_ratio + mouse_pos.x;
                    m_panY = (m_panY - mouse_pos.y) * zoom_ratio + mouse_pos.y;
                }
                
                std::cout << "Zoom: " << m_zoom << "\n";
            }
            
            // Pan with left mouse drag (changed from middle to left)
            if (ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
                m_panX += io.MouseDelta.x;
                m_panY += io.MouseDelta.y;
            }
            
            // Pan with middle mouse drag (kept as alternative)
            if (ImGui::IsMouseDragging(ImGuiMouseButton_Middle)) {
                m_panX += io.MouseDelta.x;
                m_panY += io.MouseDelta.y;
            }
            
            // Add marker with right click
            if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
                float worldX, worldY;
                ScreenToWorld(io.MousePos.x - canvas_p0.x, io.MousePos.y - canvas_p0.y, worldX, worldY);
                AddMarker(worldX, worldY, 1, "Custom Marker");
            }
        }
        
        // Render Vulnova elements and zone labels on the same canvas
        if (m_elementRenderer) {
            m_elementRenderer->Render(canvas_sz.x, canvas_sz.y, m_zoom, m_panX, m_panY);
        }
        if (m_zoneLabelsRenderer) {
            m_zoneLabelsRenderer->Render(canvas_sz.x, canvas_sz.y, m_zoom, m_panX, m_panY);
        }
    }
    ImGui::End();
}

void MapRenderer::RenderGrid() {
    // Grid rendering implementation would go here
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 canvas_p0 = ImGui::GetCursorScreenPos();
    ImVec2 canvas_sz = ImGui::GetContentRegionAvail();
    
    // Draw coordinate grid lines
    const float grid_step = 50.0f * m_zoom;
    for (float x = fmod(m_panX, grid_step); x < canvas_sz.x; x += grid_step) {
        draw_list->AddLine(
            ImVec2(canvas_p0.x + x, canvas_p0.y),
            ImVec2(canvas_p0.x + x, canvas_p0.y + canvas_sz.y),
            IM_COL32(60, 60, 60, 100)
        );
    }
    
    for (float y = fmod(m_panY, grid_step); y < canvas_sz.y; y += grid_step) {
        draw_list->AddLine(
            ImVec2(canvas_p0.x, canvas_p0.y + y),
            ImVec2(canvas_p0.x + canvas_sz.x, canvas_p0.y + y),
            IM_COL32(60, 60, 60, 100)
        );
    }
}

void MapRenderer::RenderMarkers() {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 canvas_p0 = ImGui::GetCursorScreenPos();
    
    for (const auto& marker : m_markers) {
        if (!marker.visible) continue;
        
        float screenX, screenY;
        WorldToScreen(marker.x, marker.y, screenX, screenY);
        
        ImVec2 pos(canvas_p0.x + screenX, canvas_p0.y + screenY);
        ImU32 color = IM_COL32(
            (int)(marker.color[0] * 255),
            (int)(marker.color[1] * 255),
            (int)(marker.color[2] * 255),
            (int)(marker.color[3] * 255)
        );
        
        // Draw marker based on type
        if (marker.type == 0) { // Player marker
            draw_list->AddCircleFilled(pos, 8.0f, IM_COL32(0, 255, 0, 255));
            draw_list->AddCircle(pos, 8.0f, IM_COL32(255, 255, 255, 255), 0, 2.0f);
        } else { // Custom markers
            draw_list->AddCircleFilled(pos, 6.0f, color);
            draw_list->AddCircle(pos, 6.0f, IM_COL32(255, 255, 255, 255), 0, 1.0f);
        }
        
        // Draw label
        if (!marker.label.empty()) {
            draw_list->AddText(
                ImVec2(pos.x + 12, pos.y - 8),
                IM_COL32(255, 255, 255, 255),
                marker.label.c_str()
            );
        }
    }
}

void MapRenderer::LoadMapTexture(const std::string& filePath) {
    std::cout << "Loading map texture: " << filePath << "\n";
    
    m_baseMapTexture = std::make_unique<Texture>();
    if (LoadTexture(filePath, *m_baseMapTexture)) {
        std::cout << "Map texture loaded successfully: " << m_baseMapTexture->width 
                  << "x" << m_baseMapTexture->height << "\n";
    } else {
        std::cout << "Failed to load map texture\n";
        m_baseMapTexture.reset();
    }
}

void MapRenderer::AddLayer(const std::string& name, const std::string& filePath) {
    std::cout << "Adding layer: " << name << " from " << filePath << "\n";
    
    MapLayer layer;
    layer.name = name;
    layer.texture = std::make_unique<Texture>();
    
    if (LoadTexture(filePath, *layer.texture)) {
        m_layers.push_back(std::move(layer));
        std::cout << "Layer added successfully\n";
    } else {
        std::cout << "Failed to load layer texture\n";
    }
}

bool MapRenderer::LoadTexture(const std::string& filePath, Texture& texture) {
    unsigned char* data = stbi_load(filePath.c_str(), &texture.width, &texture.height, &texture.channels, 0);
    if (!data) {
        std::cout << "Failed to load image: " << filePath << " - " << stbi_failure_reason() << "\n";
        return false;
    }
    
    // Create OpenGL texture
    glGenTextures(1, &texture.id);
    glBindTexture(GL_TEXTURE_2D, texture.id);
    
    // Set texture format
    GLenum format = GL_RGB;
    if (texture.channels == 4) format = GL_RGBA;
    else if (texture.channels == 1) format = GL_RED;
    
    // Upload texture data
    glTexImage2D(GL_TEXTURE_2D, 0, format, texture.width, texture.height, 0, format, GL_UNSIGNED_BYTE, data);
    
    // Set texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    
    std::cout << "Texture created with ID: " << texture.id << "\n";
    
    stbi_image_free(data);
    return true;
}

void MapRenderer::AddMarker(float x, float y, int type, const std::string& label) {
    Marker marker;
    marker.x = x;
    marker.y = y;
    marker.type = type;
    marker.label = label;
    
    // Set default colors based on type
    if (type == 0) { // Player
        marker.color[0] = 0.0f; marker.color[1] = 1.0f; marker.color[2] = 0.0f; marker.color[3] = 1.0f;
    } else { // Custom
        marker.color[0] = 1.0f; marker.color[1] = 0.0f; marker.color[2] = 0.0f; marker.color[3] = 1.0f;
    }
    
    m_markers.push_back(marker);
}

void MapRenderer::UpdatePlayerPosition(float x, float y) {
    // Update the first marker (player marker)
    if (!m_markers.empty() && m_markers[0].type == 0) {
        m_markers[0].x = x;
        m_markers[0].y = y;
    }
}

void MapRenderer::SetLayerVisibility(const std::string& name, bool visible) {
    for (auto& layer : m_layers) {
        if (layer.name == name) {
            layer.visible = visible;
            break;
        }
    }
}

void MapRenderer::SetLayerOpacity(const std::string& name, float opacity) {
    for (auto& layer : m_layers) {
        if (layer.name == name) {
            layer.opacity = opacity;
            break;
        }
    }
}

void MapRenderer::RemoveMarker(int index) {
    if (index >= 0 && index < static_cast<int>(m_markers.size())) {
        m_markers.erase(m_markers.begin() + index);
    }
}

void MapRenderer::ClearCustomMarkers() {
    // Remove all markers except the player marker (type 0)
    m_markers.erase(
        std::remove_if(m_markers.begin(), m_markers.end(),
                      [](const Marker& marker) { return marker.type != 0; }),
        m_markers.end()
    );
}

void MapRenderer::ScreenToWorld(float screenX, float screenY, float& worldX, float& worldY) const {
    // Convert screen coordinates to world coordinates
    worldX = (screenX - m_panX) / m_zoom;
    worldY = (screenY - m_panY) / m_zoom;
    
    // Convert to The Isle coordinate system
    worldX = MAP_MIN_X + (worldX / 1000.0f) * (MAP_MAX_X - MAP_MIN_X);
    worldY = MAP_MIN_Y + (worldY / 1000.0f) * (MAP_MAX_Y - MAP_MIN_Y);
}

void MapRenderer::WorldToScreen(float worldX, float worldY, float& screenX, float& screenY) const {
    // Convert The Isle coordinates to screen coordinates
    float normalizedX = (worldX - MAP_MIN_X) / (MAP_MAX_X - MAP_MIN_X);
    float normalizedY = (worldY - MAP_MIN_Y) / (MAP_MAX_Y - MAP_MIN_Y);
    
    screenX = normalizedX * 1000.0f * m_zoom + m_panX;
    screenY = normalizedY * 1000.0f * m_zoom + m_panY;
}

void MapRenderer::Shutdown() {
    // Cleanup OpenGL textures
    if (m_baseMapTexture && m_baseMapTexture->id > 0) {
        glDeleteTextures(1, &m_baseMapTexture->id);
        m_baseMapTexture->id = 0;
    }
    
    for (auto& layer : m_layers) {
        if (layer.texture && layer.texture->id > 0) {
            glDeleteTextures(1, &layer.texture->id);
            layer.texture->id = 0;
        }
    }
    
    m_layers.clear();
    m_markers.clear();
    std::cout << "MapRenderer shutdown.\n";
}