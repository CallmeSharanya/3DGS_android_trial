#!/bin/bash

echo "Building 3D Gaussian Splatting Android App..."

# Compile shaders first
echo "Step 1: Compiling Vulkan shaders..."
./compile_shaders.sh
if [ $? -ne 0 ]; then
    echo "Shader compilation failed!"
    exit 1
fi

# Build the Android app
echo "Step 2: Building Android app..."
./gradlew assembleDebug
if [ $? -ne 0 ]; then
    echo "Android build failed!"
    exit 1
fi

echo "Build completed successfully!"
echo "You can now install the APK on your device."
