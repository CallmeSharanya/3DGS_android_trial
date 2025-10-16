# 3D Gaussian Splatting for Android with Vulkan

This project implements 3D Gaussian Splatting rendering on Android devices using the Vulkan graphics API. It's based on the official 3D Gaussian Splatting repository and optimized for mobile GPUs.

## Features

- **Vulkan Rendering**: High-performance GPU rendering using Vulkan API
- **3D Gaussian Splatting**: Real-time rendering of 3D Gaussian splats
- **Android Support**: Native Android app with touch controls
- **PLY Model Loading**: Support for loading PLY files containing Gaussian data
- **Interactive Camera**: Touch-based camera controls for viewing the 3D scene

## Requirements

- Android API 24+ (Android 7.0)
- Vulkan-capable GPU
- Android NDK 25+
- Vulkan SDK (for shader compilation)

## Building

### Prerequisites

1. Install Android Studio with NDK
2. Install Vulkan SDK from [LunarG](https://vulkan.lunarg.com/sdk/home)
3. Ensure `glslc` (Vulkan shader compiler) is in your PATH

### Compile Shaders

Before building the app, you need to compile the Vulkan shaders:

**Windows:**
```batch
compile_shaders.bat
```

**Linux/macOS:**
```bash
chmod +x compile_shaders.sh
./compile_shaders.sh
```

### Build the App

1. Open the project in Android Studio
2. Sync the project with Gradle files
3. Build and run on a Vulkan-capable Android device

## Project Structure

```
src/main/cpp/
├── VulkanRenderer.h/cpp     # Main Vulkan rendering engine
├── VulkanUtils.h/cpp        # Vulkan utility functions
├── PlyLoader.h/cpp          # PLY file loading
├── native-lib.cpp           # JNI interface
└── shaders/                 # Vulkan shaders
    ├── gaussian_vertex.vert
    ├── gaussian_geometry.geom
    ├── gaussian_fragment.frag
    └── compiled/            # Compiled SPIR-V shaders
```

## Usage

1. Launch the app on your Android device
2. Tap "Load PLY Model" to select a PLY file containing Gaussian data
3. Use touch gestures to rotate and zoom the camera around the 3D scene
4. The app will display FPS and Gaussian count information

## Shader Pipeline

The rendering pipeline consists of three shader stages:

1. **Vertex Shader**: Processes individual Gaussian points
2. **Geometry Shader**: Expands points into quads for splatting
3. **Fragment Shader**: Renders the Gaussian splats with proper blending

## Camera Controls

- **Single finger drag**: Rotate camera around the model
- **Pinch**: Zoom in/out
- **Two finger drag**: Pan the camera

## Performance Notes

- The app is optimized for mobile GPUs
- Uses point-based rendering with geometry shader expansion
- Implements proper alpha blending for Gaussian splats
- Supports large numbers of Gaussians (tested with 100k+ points)

## Troubleshooting

### Shader Compilation Errors
- Ensure Vulkan SDK is installed and `glslc` is in PATH
- Check that shader files are in the correct location

### Vulkan Initialization Errors
- Verify the device supports Vulkan
- Check Android logs for specific error messages
- Ensure the app has proper permissions

### Performance Issues
- Reduce the number of Gaussians in your PLY file
- Check if the device has sufficient GPU memory
- Monitor FPS display for performance metrics

## License

This project is based on the official 3D Gaussian Splatting implementation and follows similar licensing terms.

## Contributing

Contributions are welcome! Please feel free to submit issues and pull requests.

## Acknowledgments

- Original 3D Gaussian Splatting paper and implementation
- Vulkan SDK and documentation
- Android NDK and Vulkan support
