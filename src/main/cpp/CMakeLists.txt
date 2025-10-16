# Sets the minimum version of CMake required to build the native library.
cmake_minimum_required(VERSION 3.22.1)

# Declares the project name.
project("gaussiansplatting")

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add our third-party directory to the include path so we can find glm and happly
include_directories(third_party)

# Find Vulkan
find_package(Vulkan REQUIRED)

# Add all of our C++ source files to the library.
add_library(
        gaussiansplatting       # This is the name of our library.
        SHARED                  # Specifies a shared library (.so file).
        native-lib.cpp
        PlyLoader.cpp
        VulkanRenderer.cpp
        VulkanUtils.cpp
)

# Find the Android logging library
find_library(
        log-lib
        log
)

# Find the Android native app glue library
find_library(
        android-lib
        android
)

# Link our library against the required libraries
target_link_libraries(
        gaussiansplatting
        ${log-lib}
        ${android-lib}
        Vulkan::Vulkan
)

# Include Vulkan headers
target_include_directories(gaussiansplatting PRIVATE ${Vulkan_INCLUDE_DIRS})