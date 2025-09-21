cmake_minimum_required(VERSION 3.16)
project(TheIsleMapApp VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages
find_package(PkgConfig REQUIRED)
pkg_check_modules(GLFW3 REQUIRED glfw3)
find_package(OpenGL REQUIRED)
pkg_check_modules(JSONCPP REQUIRED jsoncpp)

# Include directories
include_directories(include)
include_directories(external)
include_directories(external/imgui)
include_directories(external/imgui/backends)
include_directories(${GLFW3_INCLUDE_DIRS})
include_directories(${JSONCPP_INCLUDE_DIRS})

# ImGui sources
set(IMGUI_DIR external/imgui)
file(GLOB IMGUI_SOURCES ${IMGUI_DIR}/*.cpp)
set(IMGUI_SOURCES ${IMGUI_SOURCES} 
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp 
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp)

# Add STB image for texture loading
set(STB_IMAGE_DIR external/stb)

# Source files
file(GLOB_RECURSE SOURCES "src/*.cpp" "src/*.h")
# Ensure zone labels renderer is included
list(APPEND SOURCES "src/zones/ZoneLabelsRenderer.cpp")

# Create executable
add_executable(${PROJECT_NAME} 
    ${SOURCES}
    ${IMGUI_SOURCES}
)

# Link libraries
target_link_libraries(${PROJECT_NAME} 
    ${GLFW3_LIBRARIES}
    ${JSONCPP_LIBRARIES}
    OpenGL::GL
    ${CMAKE_DL_LIBS}
)

# Note: Using GLFW's built-in OpenGL loading instead of GLEW

# Compiler flags
target_compile_options(${PROJECT_NAME} PRIVATE ${GLFW3_CFLAGS_OTHER})

# Copy assets to build directory
file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})

# Windows specific settings
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
endif()