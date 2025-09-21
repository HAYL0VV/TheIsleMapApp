#pragma once

#include <memory>
#include <GLFW/glfw3.h>

class MapRenderer;

class OverlayManager {
public:
    OverlayManager();
    ~OverlayManager();
    
    bool Initialize();
    void Shutdown();
    
    // Overlay control
    void EnableOverlay(bool enable);
    bool IsOverlayEnabled() const { return m_overlayEnabled; }
    
    void SetMapRenderer(MapRenderer* renderer) { m_mapRenderer = renderer; }
    void Render();
    
    // Overlay properties
    void SetOpacity(float opacity) { m_opacity = opacity; }
    void SetSize(int width, int height);
    void SetPosition(int x, int y);
    
    bool IsResizable() const { return m_resizable; }
    bool IsDraggable() const { return m_draggable; }
    
    // Configuration
    void SetResizable(bool resizable) { m_resizable = resizable; }
    void SetDraggable(bool draggable) { m_draggable = draggable; }
    
private:
    GLFWwindow* m_overlayWindow = nullptr;
    MapRenderer* m_mapRenderer = nullptr;
    
    bool m_overlayEnabled = false;
    float m_opacity = 0.8f;
    
    // Window properties
    int m_width = 400;
    int m_height = 400;
    int m_posX = 100;
    int m_posY = 100;
    
    bool m_resizable = true;
    bool m_draggable = true;
    bool m_alwaysOnTop = true;
    
    // Input handling
    bool m_isDragging = false;
    double m_lastMouseX = 0.0;
    double m_lastMouseY = 0.0;
    
    bool CreateOverlayWindow();
    void DestroyOverlayWindow();
    void UpdateWindowAttributes();
    
    // Callbacks
    static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    static void CursorPosCallback(GLFWwindow* window, double xpos, double ypos);
    static void WindowSizeCallback(GLFWwindow* window, int width, int height);
    static void WindowCloseCallback(GLFWwindow* window);
};