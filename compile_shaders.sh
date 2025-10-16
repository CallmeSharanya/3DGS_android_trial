#!/bin/bash

echo "Compiling Vulkan shaders..."

# Check if glslc is available
if ! command -v glslc &> /dev/null; then
    echo "Error: glslc not found. Please install Vulkan SDK or add it to PATH."
    echo "Download from: https://vulkan.lunarg.com/sdk/home"
    exit 1
fi

# Create output directory
mkdir -p src/main/cpp/shaders/compiled

# Compile vertex shader
echo "Compiling vertex shader..."
glslc -fshader-stage=vertex src/main/cpp/shaders/gaussian_vertex.vert -o src/main/cpp/shaders/compiled/gaussian_vertex.vert.spv
if [ $? -ne 0 ]; then
    echo "Error compiling vertex shader"
    exit 1
fi

# Compile geometry shader
echo "Compiling geometry shader..."
glslc -fshader-stage=geometry src/main/cpp/shaders/gaussian_geometry.geom -o src/main/cpp/shaders/compiled/gaussian_geometry.geom.spv
if [ $? -ne 0 ]; then
    echo "Error compiling geometry shader"
    exit 1
fi

# Compile fragment shader
echo "Compiling fragment shader..."
glslc -fshader-stage=fragment src/main/cpp/shaders/gaussian_fragment.frag -o src/main/cpp/shaders/compiled/gaussian_fragment.frag.spv
if [ $? -ne 0 ]; then
    echo "Error compiling fragment shader"
    exit 1
fi

echo "All shaders compiled successfully!"
