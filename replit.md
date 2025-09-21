# Overview

TheIsleMapApp is a desktop C++ application for The Isle game that provides an interactive map interface. The application is built using modern C++ with a focus on real-time rendering and cross-platform compatibility. It leverages the Dear ImGui library for creating immediate-mode graphical user interfaces, providing an intuitive and responsive mapping experience for The Isle players.

# User Preferences

Preferred communication style: Simple, everyday language.

# System Architecture

## Build System and Configuration
The project uses CMake as its build system with C++17 standard requirement. The architecture is designed for cross-platform compatibility, supporting Windows, Linux, and potentially other Unix-like systems through standardized build tools.

## Graphics and Rendering Pipeline
The application implements a modern graphics stack using:
- **OpenGL 3.x** as the primary graphics API for cross-platform GPU rendering
- **GLFW3** for window management, input handling, and OpenGL context creation
- **Dear ImGui** as the immediate-mode GUI framework for creating responsive user interfaces
- **STB Image** library for texture loading and image processing capabilities

This combination provides hardware-accelerated rendering while maintaining portability across different operating systems and graphics drivers.

## User Interface Architecture
The UI is built on Dear ImGui's immediate-mode paradigm, which offers several architectural advantages:
- Real-time UI updates without complex state management
- Direct integration with the rendering loop for optimal performance
- Simplified event handling and user interaction processing
- Built-in support for themes, styling, and responsive layouts

## Coordinate System Management
The application includes a dedicated coordinate system component (`CoordinateSystem.cpp`) that handles:
- Game world coordinate transformations
- Map projection and scaling calculations
- Screen-space to world-space coordinate conversions
- Support for The Isle's specific coordinate system requirements

## Application Structure
The main application follows a clean separation of concerns:
- **Application.cpp** serves as the main entry point and application lifecycle manager
- Modular coordinate system handling for extensibility
- Clear separation between rendering, input processing, and business logic
- Header-based organization in the `include/` directory for clean API definitions

## Asset Management
The build system is configured to handle asset copying and management, ensuring that textures, fonts, and other resources are properly deployed with the application binary.

# External Dependencies

## Core Libraries
- **GLFW3** - Cross-platform window management and input handling
- **OpenGL** - Graphics rendering API for hardware acceleration
- **Dear ImGui** (v1.92+) - Immediate-mode graphical user interface library
- **STB Image** - Lightweight image loading and processing library

## Build Dependencies
- **CMake** (3.16+) - Cross-platform build system
- **pkg-config** - Library metadata management for Unix-like systems
- **GCC/Clang/MSVC** - C++17 compatible compiler toolchain

## Platform-Specific Libraries
- **Linux**: X11/Wayland display server integration via GLFW
- **Windows**: Win32 API integration for native window management
- **macOS**: Cocoa framework integration for native application behavior

## Development Tools
- **Git** - Version control with submodule support for external libraries
- **Standard C++ libraries** - STL containers, algorithms, and utilities
- **Platform-specific development kits** as required by target systems