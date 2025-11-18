# 3D Room - OpenGL C++ Application

A simple 3D room rendered using OpenGL and C++ with camera controls.

## Features

- **3D Room Environment**: A complete room with floor, ceiling, and 4 walls
- **First-Person Camera**: Mouse look and WASD movement
- **Colored Surfaces**: Each wall has a different color for visual distinction
- **Real-time Rendering**: Smooth 60fps rendering with proper depth testing

## Controls

- **Mouse**: Look around (first-person view)
- **W/A/S/D**: Move forward/left/backward/right
- **ESC**: Exit application

## Requirements

- OpenGL 3.3 or higher
- GLFW3
- GLEW
- GLM (OpenGL Mathematics)
- CMake 3.12+
- C++17 compatible compiler

## Building

### macOS (with Homebrew)

```bash
# Install dependencies
brew install glfw glew glm cmake

# Build
mkdir build
cd build
cmake ..
make

# Run
./Room3D
```

### Linux (Ubuntu/Debian)

```bash
# Install dependencies
sudo apt update
sudo apt install libglfw3-dev libglew-dev libglm-dev cmake build-essential

# Build
mkdir build
cd build
cmake ..
make

# Run
./Room3D
```

### Windows (with vcpkg)

```cmd
# Install dependencies with vcpkg
vcpkg install glfw3 glew glm

# Build
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=[path to vcpkg]/scripts/buildsystems/vcpkg.cmake
cmake --build .

# Run
.\Room3D.exe
```

## Project Structure

```
room/
├── main.cpp              # Main application code
├── vertex_shader.glsl    # Vertex shader
├── fragment_shader.glsl  # Fragment shader
├── CMakeLists.txt       # Build configuration
└── README.md           # This file
```

## Room Layout

- **Floor**: Brown wooden texture
- **Ceiling**: Light gray
- **Front Wall**: Light blue
- **Back Wall**: Medium blue
- **Left Wall**: Warm beige
- **Right Wall**: Light peach
- **Dimensions**: 10x10 units floor, 3 units height

## Technical Details

- Uses modern OpenGL (3.3 Core Profile)
- Vertex Array Objects (VAO) for efficient rendering
- Matrix transformations with GLM
- Simple Phong-like coloring without textures
- Perspective projection with proper depth testing

## Troubleshooting

### Common Issues

1. **Black screen**: Make sure shaders compiled successfully
2. **Window doesn't open**: Check OpenGL version support
3. **Build errors**: Verify all dependencies are installed
4. **Segmentation fault**: Ensure GLEW is initialized after creating OpenGL context

### Debug Tips

- Check console output for shader compilation errors
- Verify OpenGL version with `glxinfo | grep OpenGL` (Linux)
- Use `gdb` or similar debugger for crash analysis