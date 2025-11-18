cmake_minimum_required(VERSION 3.12)
project(Room3D)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages
find_package(PkgConfig REQUIRED)
find_package(glfw3 REQUIRED)
find_package(GLEW REQUIRED)
find_package(glm REQUIRED)
find_package(OpenGL REQUIRED)

# Add executable
add_executable(${PROJECT_NAME} main.cpp)

# Link libraries
target_link_libraries(${PROJECT_NAME}
    glfw
    GLEW::GLEW
    OpenGL::GL
)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    ${GLM_INCLUDE_DIRS}
)

# Copy shaders to build directory
configure_file(${CMAKE_SOURCE_DIR}/vertex_shader.glsl ${CMAKE_BINARY_DIR}/vertex_shader.glsl COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/fragment_shader.glsl ${CMAKE_BINARY_DIR}/fragment_shader.glsl COPYONLY)

# Compiler-specific options
if(APPLE)
    target_compile_definitions(${PROJECT_NAME} PRIVATE GL_SILENCE_DEPRECATION)
endif()