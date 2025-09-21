#include "OverlayManager.h"
#include "MapRenderer.h"
#include <imgui/imgui.h>
#include <imgui/backends/imgui_impl_glfw.h>
#include <imgui/backends/imgui_impl_opengl3.h>
#include <GL/gl.h>
#include <iostream>

OverlayManager* g_overlayManager = nullptr;

OverlayManager::OverlayManager() {
    g_overlayManager = this;
}

OverlayManager::~OverlayManager() {
    g_overlayManager = nullptr;
}

bool OverlayManager::Initialize() {
    std::cout << "Initializing OverlayManager...\n";
    return true;
}

void OverlayManager::EnableOverlay(bool enable) {
    if (enable == m_overlayEnabled) {
        return;
    }
    
    m_overlayEnabled = enable;
    
    if (enable) {
        if (!CreateOverlayWindow()) {
            std::cout << "Failed to create overlay window\n";
            m_overlayEnabled = false;
            return;
        }
        std::cout << "Overlay enabled\n";
    } else {
        DestroyOverlayWindow();
        std::cout << "Overlay disabled\n";
    }
}

void OverlayManager::Render() {
    if (!m_overlayEnabled || !m_overlayWindow) {
        return;
    }
    
    // Make overlay window current context
    glfwMakeContextCurrent(m_overlayWindow);
    
    int display_w, display_h;
    glfwGetFramebufferSize(m_overlayWindow, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    
    // Clear with transparent background
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Enable blending for transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    // Start ImGui frame for overlay
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    
    // Create a full-window transparent overlay
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2((float)display_w, (float)display_h));
    
    ImGuiWindowFlags overlay_flags = ImGuiWindowFlags_NoTitleBar | 
                                   ImGuiWindowFlags_NoResize | 
                                   ImGuiWindowFlags_NoMove | 
                                   ImGuiWindowFlags_NoScrollbar | 
                                   ImGuiWindowFlags_NoSavedSettings |
                                   ImGuiWindowFlags_NoBackground;
    
    if (ImGui::Begin("Overlay", nullptr, overlay_flags)) {
        // Render mini-map in overlay
        if (m_mapRenderer) {
            // Create a small map window in the overlay
            ImVec2 miniMapSize(200, 200);
            ImVec2 miniMapPos(10, 10);
            
            ImGui::SetNextWindowPos(miniMapPos);
            ImGui::SetNextWindowSize(miniMapSize);
            
            if (ImGui::Begin("MiniMap", nullptr, 
                           ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | 
                           ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar)) {
                
                // Render a simplified version of the map
                ImVec2 canvas_p0 = ImGui::GetCursorScreenPos();
                ImVec2 canvas_sz = ImGui::GetContentRegionAvail();
                ImDrawList* draw_list = ImGui::GetWindowDrawList();
                
                // Semi-transparent background
                draw_list->AddRectFilled(canvas_p0, 
                                       ImVec2(canvas_p0.x + canvas_sz.x, canvas_p0.y + canvas_sz.y), 
                                       IM_COL32(20, 25, 30, 200));
                
                // Draw mini-map content
                draw_list->AddRect(canvas_p0, 
                                 ImVec2(canvas_p0.x + canvas_sz.x, canvas_p0.y + canvas_sz.y), 
                                 IM_COL32(100, 100, 100, 255), 0.0f, 0, 2.0f);
                
                // Add title
                draw_list->AddText(ImVec2(canvas_p0.x + 5, canvas_p0.y + 5), 
                                 IM_COL32(255, 255, 255, 255), "Mini-Map");
                
                // TODO: Add simplified markers and player position
                // Draw player marker
                ImVec2 center(canvas_p0.x + canvas_sz.x * 0.5f, canvas_p0.y + canvas_sz.y * 0.5f);
                draw_list->AddCircleFilled(center, 4.0f, IM_COL32(0, 255, 0, 255));
                draw_list->AddCircle(center, 4.0f, IM_COL32(255, 255, 255, 255), 0, 1.0f);
            }
            ImGui::End();
        }
        
        // Add controls for overlay
        ImVec2 controlPos(220, 10);
        ImGui::SetNextWindowPos(controlPos);
        ImGui::SetNextWindowSize(ImVec2(120, 60));
        
        if (ImGui::Begin("OverlayControls", nullptr, 
                       ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | 
                       ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar)) {
            
            if (ImGui::Button("Hide Overlay")) {
                EnableOverlay(false);
            }
            
            ImGui::SliderFloat("##opacity", &m_opacity, 0.1f, 1.0f, "%.1f");
        }
        ImGui::End();
    }
    ImGui::End();
    
    // Render ImGui
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    
    glfwSwapBuffers(m_overlayWindow);
}

bool OverlayManager::CreateOverlayWindow() {
    // Create a transparent, always-on-top window
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_FLOATING, GLFW_TRUE);
    glfwWindowHint(GLFW_RESIZABLE, m_resizable ? GLFW_TRUE : GLFW_FALSE);
    glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);  // No window borders/title bar
    glfwWindowHint(GLFW_TRANSPARENT_FRAMEBUFFER, GLFW_TRUE);
    
    m_overlayWindow = glfwCreateWindow(m_width, m_height, "The Isle Map Overlay", nullptr, nullptr);
    if (!m_overlayWindow) {
        std::cout << "Failed to create overlay window\n";
        return false;
    }
    
    glfwSetWindowPos(m_overlayWindow, m_posX, m_posY);
    glfwSetWindowUserPointer(m_overlayWindow, this);
    
    // Set callbacks
    glfwSetMouseButtonCallback(m_overlayWindow, MouseButtonCallback);
    glfwSetCursorPosCallback(m_overlayWindow, CursorPosCallback);
    glfwSetWindowSizeCallback(m_overlayWindow, WindowSizeCallback);
    glfwSetWindowCloseCallback(m_overlayWindow, WindowCloseCallback);
    
    // Initialize ImGui for overlay window
    glfwMakeContextCurrent(m_overlayWindow);
    ImGui_ImplGlfw_InitForOpenGL(m_overlayWindow, true);
    
    UpdateWindowAttributes();
    
    return true;
}

void OverlayManager::DestroyOverlayWindow() {
    if (m_overlayWindow) {
        glfwDestroyWindow(m_overlayWindow);
        m_overlayWindow = nullptr;
    }
}

void OverlayManager::UpdateWindowAttributes() {
    if (!m_overlayWindow) return;
    
    // Set window opacity
    glfwSetWindowOpacity(m_overlayWindow, m_opacity);
}

void OverlayManager::SetSize(int width, int height) {
    m_width = width;
    m_height = height;
    
    if (m_overlayWindow) {
        glfwSetWindowSize(m_overlayWindow, width, height);
    }
}

void OverlayManager::SetPosition(int x, int y) {
    m_posX = x;
    m_posY = y;
    
    if (m_overlayWindow) {
        glfwSetWindowPos(m_overlayWindow, x, y);
    }
}

void OverlayManager::Shutdown() {
    DestroyOverlayWindow();
    std::cout << "OverlayManager shutdown.\n";
}

// Static callback functions
void OverlayManager::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    if (!g_overlayManager) return;
    
    if (button == GLFW_MOUSE_BUTTON_LEFT && g_overlayManager->m_draggable) {
        if (action == GLFW_PRESS) {
            g_overlayManager->m_isDragging = true;
            glfwGetCursorPos(window, &g_overlayManager->m_lastMouseX, &g_overlayManager->m_lastMouseY);
        } else if (action == GLFW_RELEASE) {
            g_overlayManager->m_isDragging = false;
        }
    }
}

void OverlayManager::CursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
    if (!g_overlayManager || !g_overlayManager->m_isDragging) return;
    
    double deltaX = xpos - g_overlayManager->m_lastMouseX;
    double deltaY = ypos - g_overlayManager->m_lastMouseY;
    
    int windowX, windowY;
    glfwGetWindowPos(window, &windowX, &windowY);
    
    glfwSetWindowPos(window, 
                    windowX + static_cast<int>(deltaX), 
                    windowY + static_cast<int>(deltaY));
}

void OverlayManager::WindowSizeCallback(GLFWwindow* window, int width, int height) {
    if (!g_overlayManager) return;
    
    g_overlayManager->m_width = width;
    g_overlayManager->m_height = height;
}

void OverlayManager::WindowCloseCallback(GLFWwindow* window) {
    if (!g_overlayManager) return;
    
    g_overlayManager->EnableOverlay(false);
}