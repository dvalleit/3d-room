#!/bin/bash

# Build script for 3D Room application
# This script handles dependency installation and building on macOS and Linux

set -e  # Exit on any error

echo "Building 3D Room OpenGL Application..."

# Detect OS
if [[ "$OSTYPE" == "darwin"* ]]; then
    OS="macOS"
    echo "Detected macOS"
    
    # Check if Homebrew is installed
    if ! command -v brew &> /dev/null; then
        echo "Error: Homebrew is required but not installed."
        echo "Please install Homebrew: https://brew.sh/"
        exit 1
    fi
    
    # Install dependencies if needed
    echo "Checking dependencies..."
    brew list glfw &> /dev/null || brew install glfw
    brew list glew &> /dev/null || brew install glew
    brew list glm &> /dev/null || brew install glm
    brew list cmake &> /dev/null || brew install cmake
    
elif [[ "$OSTYPE" == "linux-gnu"* ]]; then
    OS="Linux"
    echo "Detected Linux"
    
    # Check if running as root (for apt install)
    if [[ $EUID -eq 0 ]]; then
        APT_CMD="apt"
    else
        APT_CMD="sudo apt"
    fi
    
    # Update package list
    echo "Updating package list..."
    $APT_CMD update
    
    # Install dependencies
    echo "Installing dependencies..."
    $APT_CMD install -y libglfw3-dev libglew-dev libglm-dev cmake build-essential
    
else
    echo "Error: Unsupported operating system: $OSTYPE"
    echo "This script supports macOS and Linux only."
    echo "For Windows, please use vcpkg and Visual Studio."
    exit 1
fi

# Create and enter build directory
echo "Setting up build directory..."
rm -rf build
mkdir build
cd build

# Configure with CMake
echo "Configuring with CMake..."
cmake ..

# Build the project
echo "Building project..."
make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

echo "\n✅ Build completed successfully!"
echo "\n🎮 To run the application:"
echo "   cd build && ./Room3D"
echo "\n📖 Controls:"
echo "   - Mouse: Look around"
echo "   - WASD: Move"
echo "   - ESC: Exit"
echo "\n🏠 Enjoy exploring your 3D room!"
