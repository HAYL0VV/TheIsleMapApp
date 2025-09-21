#pragma once

#include <memory>
#include <GLFW/glfw3.h>

class MapRenderer;
class UIManager;
class CoordinateSystem;
class OverlayManager;
class ElementRenderer;
class ZoneLabelsRenderer;

class Application {
public:
    Application();
    ~Application();
    
    bool Initialize();
    void Run();
    void Shutdown();
    
private:
    GLFWwindow* m_window = nullptr;
    std::unique_ptr<MapRenderer> m_mapRenderer;
    std::unique_ptr<UIManager> m_uiManager;
    std::unique_ptr<CoordinateSystem> m_coordinateSystem;
    std::unique_ptr<OverlayManager> m_overlayManager;
    std::unique_ptr<ElementRenderer> m_elementRenderer;
    std::unique_ptr<ZoneLabelsRenderer> m_zoneLabelsRenderer;
    
    bool m_isRunning = false;
    bool m_overlayMode = false;
    
    void Update();
    void Render();
    void HandleInput();
    
    static void WindowCloseCallback(GLFWwindow* window);
    static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
};