#include "Application.h"
#include <iostream>

int main() {
    std::cout << "Starting The Isle Map Application...\n";
    
    Application app;
    
    if (!app.Initialize()) {
        std::cerr << "Failed to initialize application!\n";
        return -1;
    }
    
    std::cout << "Application initialized successfully.\n";
    app.Run();
    
    std::cout << "Shutting down application...\n";
    app.Shutdown();
    
    return 0;
}