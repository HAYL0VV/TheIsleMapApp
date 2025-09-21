#pragma once

#include <string>
#include <functional>
#include <thread>
#include <atomic>

struct Coordinates {
    float x = 0.0f;
    float y = 0.0f;
    bool valid = false;
};

class CoordinateSystem {
public:
    CoordinateSystem();
    ~CoordinateSystem();
    
    bool Initialize();
    void Shutdown();
    
    // Coordinate retrieval methods
    void StartAutoUpdate(std::function<void(const Coordinates&)> callback);
    void StopAutoUpdate();
    bool IsAutoUpdateRunning() const { return m_autoUpdateRunning; }
    
    // Manual coordinate input
    bool ParseCoordinates(const std::string& input, Coordinates& coords);
    void SetManualCoordinates(const Coordinates& coords);
    
    // Current coordinates
    const Coordinates& GetCurrentCoordinates() const { return m_currentCoordinates; }
    
    // Coordinate source configuration
    enum class CoordinateSource {
        Manual,
        Clipboard,
        MemoryRead,  // Future implementation
        OCR          // Future implementation
    };
    
    void SetCoordinateSource(CoordinateSource source) { m_coordinateSource = source; }
    CoordinateSource GetCoordinateSource() const { return m_coordinateSource; }
    
    // Clipboard detection interval
    void SetClipboardInterval(int seconds) { m_clipboardIntervalSeconds = seconds; }
    int GetClipboardInterval() const { return m_clipboardIntervalSeconds; }
    
private:
    Coordinates m_currentCoordinates;
    CoordinateSource m_coordinateSource = CoordinateSource::Manual;
    int m_clipboardIntervalSeconds = 20; // Default 20 seconds
    
    // Auto-update system
    std::atomic<bool> m_autoUpdateRunning{false};
    std::thread m_updateThread;
    std::function<void(const Coordinates&)> m_updateCallback;
    
    // Coordinate detection methods
    void UpdateLoop();
    bool CheckClipboard(Coordinates& coords);
    bool CheckMemoryRead(Coordinates& coords);  // Placeholder for future
    bool CheckOCR(Coordinates& coords);         // Placeholder for future
    
    // Utility functions
    bool IsValidCoordinate(float x, float y) const;
    std::string GetClipboardText();
};