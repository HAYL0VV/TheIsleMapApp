#include "Application.h"
#include "MapRenderer.h"
#include "UIManager.h"
#include "CoordinateSystem.h"
#include "OverlayManager.h"
#include "ElementRenderer.h"
#include "ZoneLabels.h"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <GLFW/glfw3.h>
#include <iostream>

Application* g_application = nullptr;

Application::Application() {
    g_application = this;
    m_mapRenderer = std::make_unique<MapRenderer>();
    m_uiManager = std::make_unique<UIManager>();
    m_coordinateSystem = std::make_unique<CoordinateSystem>();
    m_overlayManager = std::make_unique<OverlayManager>();
    m_elementRenderer = std::make_unique<ElementRenderer>();
    m_zoneLabelsRenderer = std::make_unique<ZoneLabelsRenderer>();
}

Application::~Application() {
    g_application = nullptr;
}

bool Application::Initialize() {
    // Initialize GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return false;
    }
    
    // Create window
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    m_window = glfwCreateWindow(1200, 800, "The Isle Interactive Map", nullptr, nullptr);
    if (!m_window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return false;
    }
    
    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1); // Enable vsync
    
    // Initialize OpenGL context (GLFW handles this)
    
    // Set callbacks
    glfwSetWindowCloseCallback(m_window, WindowCloseCallback);
    glfwSetKeyCallback(m_window, KeyCallback);
    glfwSetWindowUserPointer(m_window, this);
    
    // Initialize ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    
    // Setup ImGui style
    ImGui::StyleColorsDark();
    
    // Initialize ImGui backends
    ImGui_ImplGlfw_InitForOpenGL(m_window, true);
    ImGui_ImplOpenGL3_Init("#version 130");
    
    // Initialize components
    if (!m_mapRenderer->Initialize()) {
        std::cerr << "Failed to initialize MapRenderer\n";
        return false;
    }
    
    if (!m_uiManager->Initialize()) {
        std::cerr << "Failed to initialize UIManager\n";
        return false;
    }
    
    if (!m_coordinateSystem->Initialize()) {
        std::cerr << "Failed to initialize CoordinateSystem\n";
        return false;
    }
    
    if (!m_overlayManager->Initialize()) {
        std::cerr << "Failed to initialize OverlayManager\n";
        return false;
    }
    
    if (!m_elementRenderer->Initialize()) {
        std::cerr << "Failed to initialize ElementRenderer\n";
        return false;
    }
    
    if (!m_zoneLabelsRenderer->Initialize()) {
        std::cerr << "Failed to initialize ZoneLabelsRenderer\n";
        return false;
    }
    
    // Connect components
    m_uiManager->SetMapRenderer(m_mapRenderer.get());
    m_uiManager->SetCoordinateSystem(m_coordinateSystem.get());
    m_uiManager->SetElementRenderer(m_elementRenderer.get());
    m_overlayManager->SetMapRenderer(m_mapRenderer.get());
    
    // Set up UI callbacks
    m_uiManager->SetToggleOverlayCallback([this](bool enable) {
        m_overlayMode = enable;
        m_overlayManager->EnableOverlay(enable);
    });
    
    // Set up coordinate update callback
    m_coordinateSystem->StartAutoUpdate([this](const Coordinates& coords) {
        if (coords.valid) {
            m_mapRenderer->UpdatePlayerPosition(coords.x, coords.y);
            std::cout << "Position mise à jour: X=" << coords.x << " Y=" << coords.y << "\n";
        }
    });
    
    // Set default coordinate source to Clipboard for auto-detection
    m_coordinateSystem->SetCoordinateSource(CoordinateSystem::CoordinateSource::Clipboard);
    
    // Load map assets (using Gateway map that was working)
    m_mapRenderer->LoadMapTexture("assets/maps/gateway-map.png");
    m_mapRenderer->AddLayer("water", "assets/maps/water-layer.png");
    m_mapRenderer->AddLayer("sanctuaries", "assets/maps/sanctuaries-layer.png");
    m_mapRenderer->AddLayer("migration", "assets/maps/migration-layer.png");
    m_mapRenderer->AddLayer("structures", "assets/maps/structures-layer.png");
    // Load element data - now using colored circles instead of textures
    m_elementRenderer->LoadElementsFromJson("assets/data/vulnona-elements.json");
    
    // Load zone labels from image analysis
    m_zoneLabelsRenderer->LoadLabelsFromJson("assets/data/zone-labels.json");
    
    m_isRunning = true;
    std::cout << "Application components initialized successfully.\n";
    
    return true;
}

void Application::Run() {
    while (m_isRunning && !glfwWindowShouldClose(m_window)) {
        glfwPollEvents();
        
        Update();
        Render();
        
        glfwSwapBuffers(m_window);
    }
}

void Application::Update() {
    HandleInput();
}

void Application::Render() {
    int display_w, display_h;
    glfwGetFramebufferSize(m_window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Start ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    
    // Render map (will be in ImGui window)
    m_mapRenderer->Render(static_cast<float>(display_w), static_cast<float>(display_h));
    
    // Render elements and zone labels on the map
    // TODO: Get proper zoom/offset values from MapRenderer
    if (m_elementRenderer && ImGui::Begin("Map Viewer")) {
        m_elementRenderer->Render(static_cast<float>(display_w), static_cast<float>(display_h), 1.0f, 0.0f, 0.0f);
        m_zoneLabelsRenderer->Render(static_cast<float>(display_w), static_cast<float>(display_h), 1.0f, 0.0f, 0.0f);
        ImGui::End();
    }
    
    // Render UI
    m_uiManager->Render();
    
    // Render overlay if enabled
    if (m_overlayMode) {
        m_overlayManager->Render();
    }
    
    // Render ImGui
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Application::HandleInput() {
    // Handle application-level input
    if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        m_isRunning = false;
    }
}

void Application::Shutdown() {
    if (m_coordinateSystem) {
        m_coordinateSystem->Shutdown();
    }
    
    if (m_overlayManager) {
        m_overlayManager->Shutdown();
    }
    
    if (m_uiManager) {
        m_uiManager->Shutdown();
    }
    
    if (m_mapRenderer) {
        m_mapRenderer->Shutdown();
    }
    
    // Cleanup ImGui
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    
    // Cleanup GLFW
    if (m_window) {
        glfwDestroyWindow(m_window);
    }
    glfwTerminate();
}

void Application::WindowCloseCallback(GLFWwindow* window) {
    if (g_application) {
        g_application->m_isRunning = false;
    }
}

void Application::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_O && action == GLFW_PRESS && mods == GLFW_MOD_CONTROL) {
        // Toggle overlay mode with Ctrl+O
        if (g_application) {
            g_application->m_overlayMode = !g_application->m_overlayMode;
            g_application->m_overlayManager->EnableOverlay(g_application->m_overlayMode);
        }
    }
}