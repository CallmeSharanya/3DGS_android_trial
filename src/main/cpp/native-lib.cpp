#include <jni.h>
#include <string>
#include <vector>
#include <memory> // Required for std::unique_ptr
#include <android/log.h>
#include <vulkan/vulkan.h>

#include "PlyLoader.h"
#include "VulkanRenderer.h"
#include "VulkanUtils.h"

// Define a logging tag for our app for easy filtering in Logcat
#define LOG_TAG "GaussianSplatting"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// Vulkan objects
static VkInstance g_instance = VK_NULL_HANDLE;
static VkDebugUtilsMessengerEXT g_debugMessenger = VK_NULL_HANDLE;
static VkPhysicalDevice g_physicalDevice = VK_NULL_HANDLE;
static VkDevice g_device = VK_NULL_HANDLE;
static VkSurfaceKHR g_surface = VK_NULL_HANDLE;
static VkQueue g_graphicsQueue = VK_NULL_HANDLE;
static VkQueue g_presentQueue = VK_NULL_HANDLE;

// A smart pointer to manage the lifecycle of our C++ renderer object.
// This ensures it's automatically cleaned up when the app closes.
static std::unique_ptr<VulkanRenderer> g_renderer;

// JNI function corresponding to GaussianRenderer.nativeInit()
extern "C" JNIEXPORT void JNICALL
Java_com_research_gaussiansplatting_GaussianRenderer_nativeInit(
        JNIEnv* env,
        jobject /* this */) {
    LOGI("Native: nativeInit() called.");
    
    try {
        // Initialize Vulkan
        auto extensions = VulkanUtils::getRequiredExtensions();
        g_instance = VulkanUtils::createInstance(extensions);
        
        // Create debug messenger
        if (VulkanUtils::checkValidationLayerSupport()) {
            VkDebugUtilsMessengerCreateInfoEXT createInfo{};
            createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
            createInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | 
                                       VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | 
                                       VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
            createInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | 
                                   VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | 
                                   VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
            createInfo.pfnUserCallback = VulkanUtils::debugCallback;
            
            if (VulkanUtils::CreateDebugUtilsMessengerEXT(g_instance, &createInfo, nullptr, &g_debugMessenger) != VK_SUCCESS) {
                LOGE("Failed to set up debug messenger!");
            }
        }
        
        // Pick physical device
        g_physicalDevice = VulkanUtils::pickPhysicalDevice(g_instance, g_surface);
        
        // Create logical device
        VulkanUtils::QueueFamilyIndices indices = VulkanUtils::findQueueFamilies(g_physicalDevice, g_surface);
        g_device = VulkanUtils::createLogicalDevice(g_physicalDevice, indices);
        
        // Get queues
        vkGetDeviceQueue(g_device, indices.graphicsFamily.value(), 0, &g_graphicsQueue);
        vkGetDeviceQueue(g_device, indices.presentFamily.value(), 0, &g_presentQueue);
        
        // Create renderer
        if (!g_renderer) {
            g_renderer = std::make_unique<VulkanRenderer>();
        }
        
        // Initialize the Vulkan renderer
        if (!g_renderer->init(g_instance, g_physicalDevice, g_device, g_surface, 
                             indices.graphicsFamily.value(), indices.presentFamily.value(),
                             g_graphicsQueue, g_presentQueue)) {
            LOGE("Failed to initialize Vulkan renderer!");
        }
        
    } catch (const std::exception& e) {
        LOGE("Exception in nativeInit: %s", e.what());
    }
}

// JNI function corresponding to GaussianRenderer.nativeResize()
extern "C" JNIEXPORT void JNICALL
Java_com_research_gaussiansplatting_GaussianRenderer_nativeResize(
        JNIEnv* env,
        jobject /* this */,
        jint width,
        jint height) {
    LOGI("Native: nativeResize() called with width %d, height %d.", width, height);
    if (g_renderer) {
        // Forward the new dimensions to our renderer
        g_renderer->resize(static_cast<uint32_t>(width), static_cast<uint32_t>(height));
    }
}

// JNI function corresponding to GaussianRenderer.nativeRender()
extern "C" JNIEXPORT void JNICALL
Java_com_research_gaussiansplatting_GaussianRenderer_nativeRender(
        JNIEnv* env,
        jobject /* this */,
        jfloatArray viewMatrix,
        jfloatArray projectionMatrix) {

    // This is the main render loop, called every frame.
    if (g_renderer) {
        // Get direct access to the float arrays from Kotlin/Java
        jfloat* view = env->GetFloatArrayElements(viewMatrix, nullptr);
        jfloat* proj = env->GetFloatArrayElements(projectionMatrix, nullptr);

        // Call the C++ draw function
        g_renderer->draw(view, proj);

        // Release the arrays to prevent memory leaks
        env->ReleaseFloatArrayElements(viewMatrix, view, 0);
        env->ReleaseFloatArrayElements(projectionMatrix, proj, 0);
    }
}

// JNI function corresponding to GaussianRenderer.nativeLoadPLY()
extern "C" JNIEXPORT jint JNICALL
Java_com_research_gaussiansplatting_GaussianRenderer_nativeLoadPLY(
        JNIEnv* env,
        jobject /* this */,
        jstring path) {

    // Get the file path from a Java String to a C++ string
    const char *nativePath = env->GetStringUTFChars(path, 0);
    LOGI("Native: nativeLoadPLY() called with path: %s", nativePath);

    // Use our PlyLoader to read the file into a temporary vector on the CPU
    std::vector<GaussianData> gaussians = PlyLoader::loadPly(nativePath);

    // Release the path string
    env->ReleaseStringUTFChars(path, nativePath);

    // If the renderer exists and data was loaded, upload it to the GPU
    if (g_renderer && !gaussians.empty()) {
        g_renderer->uploadGaussianData(gaussians);
    }

    // Return the number of loaded Gaussians back to the Kotlin UI
    return gaussians.size();
}

// JNI function corresponding to GaussianRenderer.nativeCleanup()
extern "C" JNIEXPORT void JNICALL
Java_com_research_gaussiansplatting_GaussianRenderer_nativeCleanup(
        JNIEnv* env,
        jobject /* this */) {
    LOGI("Native: nativeCleanup() called.");
    
    // Clean up renderer
    g_renderer.reset();
    
    // Clean up Vulkan objects
    if (g_device != VK_NULL_HANDLE) {
        vkDeviceWaitIdle(g_device);
        vkDestroyDevice(g_device, nullptr);
        g_device = VK_NULL_HANDLE;
    }
    
    if (g_surface != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(g_instance, g_surface, nullptr);
        g_surface = VK_NULL_HANDLE;
    }
    
    if (g_debugMessenger != VK_NULL_HANDLE) {
        VulkanUtils::DestroyDebugUtilsMessengerEXT(g_instance, g_debugMessenger, nullptr);
        g_debugMessenger = VK_NULL_HANDLE;
    }
    
    if (g_instance != VK_NULL_HANDLE) {
        vkDestroyInstance(g_instance, nullptr);
        g_instance = VK_NULL_HANDLE;
    }
}

// JNI function to create Vulkan surface
extern "C" JNIEXPORT void JNICALL
Java_com_research_gaussiansplatting_GaussianRenderer_nativeCreateSurface(
        JNIEnv* env,
        jobject /* this */,
        jobject surface) {
    LOGI("Native: nativeCreateSurface() called.");
    
    if (g_instance != VK_NULL_HANDLE) {
        // Create Android surface
        VkAndroidSurfaceCreateInfoKHR createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR;
        createInfo.window = surface;
        
        if (vkCreateAndroidSurfaceKHR(g_instance, &createInfo, nullptr, &g_surface) != VK_SUCCESS) {
            LOGE("Failed to create Android surface!");
        }
    }
}
