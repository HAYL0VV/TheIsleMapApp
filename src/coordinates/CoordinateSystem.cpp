#include "CoordinateSystem.h"
#include <regex>
#include <iostream>
#include <chrono>
#include <thread>
#include <GLFW/glfw3.h>

CoordinateSystem::CoordinateSystem() = default;
CoordinateSystem::~CoordinateSystem() = default;

bool CoordinateSystem::Initialize() {
    std::cout << "Initializing CoordinateSystem...\n";
    return true;
}

void CoordinateSystem::StartAutoUpdate(std::function<void(const Coordinates&)> callback) {
    if (m_autoUpdateRunning) {
        StopAutoUpdate();
    }
    
    m_updateCallback = callback;
    m_autoUpdateRunning = true;
    
    m_updateThread = std::thread(&CoordinateSystem::UpdateLoop, this);
    
    std::cout << "Auto-update started for coordinate detection.\n";
}

void CoordinateSystem::StopAutoUpdate() {
    if (m_autoUpdateRunning) {
        m_autoUpdateRunning = false;
        
        if (m_updateThread.joinable()) {
            m_updateThread.join();
        }
        
        std::cout << "Auto-update stopped.\n";
    }
}

void CoordinateSystem::UpdateLoop() {
    while (m_autoUpdateRunning) {
        Coordinates newCoords;
        bool coordsUpdated = false;
        
        switch (m_coordinateSource) {
            case CoordinateSource::Clipboard:
                coordsUpdated = CheckClipboard(newCoords);
                break;
                
            case CoordinateSource::MemoryRead:
                coordsUpdated = CheckMemoryRead(newCoords);
                break;
                
            case CoordinateSource::OCR:
                coordsUpdated = CheckOCR(newCoords);
                break;
                
            default:
                break;
        }
        
        if (coordsUpdated && (newCoords.x != m_currentCoordinates.x || newCoords.y != m_currentCoordinates.y)) {
            m_currentCoordinates = newCoords;
            
            if (m_updateCallback) {
                m_updateCallback(m_currentCoordinates);
            }
        }
        
        // Update every X seconds for clipboard, or 500ms for other sources
        auto sleepDuration = (m_coordinateSource == CoordinateSource::Clipboard) ? 
                           std::chrono::seconds(m_clipboardIntervalSeconds) : 
                           std::chrono::milliseconds(500);
        std::this_thread::sleep_for(sleepDuration);
    }
}

bool CoordinateSystem::CheckClipboard(Coordinates& coords) {
    try {
        std::string clipboardText = GetClipboardText();
        return ParseCoordinates(clipboardText, coords);
    } catch (const std::exception& e) {
        return false;
    }
}

bool CoordinateSystem::CheckMemoryRead(Coordinates& coords) {
    // TODO: Implement memory reading for The Isle process
    // This would require process memory access and finding the coordinate memory addresses
    // For now, return false to indicate no coordinates found
    return false;
}

bool CoordinateSystem::CheckOCR(Coordinates& coords) {
    // TODO: Implement OCR for reading coordinates from screen
    // This would require screen capture and text recognition
    // For now, return false to indicate no coordinates found
    return false;
}

bool CoordinateSystem::ParseCoordinates(const std::string& input, Coordinates& coords) {
    // Regular expression to match The Isle coordinate format
    // Examples: "X: -1234.56 Y: 789.12", "X:-1234.56 Y:789.12", etc.
    std::regex coordRegex(R"(X\s*:\s*(-?\d+\.?\d*)\s+Y\s*:\s*(-?\d+\.?\d*))", std::regex_constants::icase);
    std::smatch matches;
    
    if (std::regex_search(input, matches, coordRegex)) {
        try {
            float x = std::stof(matches[1].str());
            float y = std::stof(matches[2].str());
            
            if (IsValidCoordinate(x, y)) {
                coords.x = x;
                coords.y = y;
                coords.valid = true;
                return true;
            }
        } catch (const std::exception& e) {
            std::cout << "Error parsing coordinates: " << e.what() << "\n";
        }
    }
    
    coords.valid = false;
    return false;
}

void CoordinateSystem::SetManualCoordinates(const Coordinates& coords) {
    m_currentCoordinates = coords;
    
    if (m_updateCallback && coords.valid) {
        m_updateCallback(coords);
    }
}

bool CoordinateSystem::IsValidCoordinate(float x, float y) const {
    // The Isle map bounds (from islemaps.com)
    const float MIN_X = -3400.0f;
    const float MAX_X = 3500.0f;
    const float MIN_Y = -3400.0f;
    const float MAX_Y = 3500.0f;
    
    return (x >= MIN_X && x <= MAX_X && y >= MIN_Y && y <= MAX_Y);
}

std::string CoordinateSystem::GetClipboardText() {
    // Get clipboard text using GLFW
    GLFWwindow* window = glfwGetCurrentContext();
    if (window) {
        const char* clipboardText = glfwGetClipboardString(window);
        if (clipboardText) {
            return std::string(clipboardText);
        }
    }
    return "";
}

void CoordinateSystem::Shutdown() {
    StopAutoUpdate();
    std::cout << "CoordinateSystem shutdown.\n";
}