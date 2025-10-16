#ifndef VULKANUTILS_H
#define VULKANUTILS_H

#include <vulkan/vulkan.h>
#include <vector>
#include <string>
#include <android/log.h>

#define LOG_TAG "VulkanUtils"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace VulkanUtils {
    
    // Validation layer names
    const std::vector<const char*> validationLayers = {
        "VK_LAYER_KHRONOS_validation"
    };
    
    // Device extensions
    const std::vector<const char*> deviceExtensions = {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME
    };
    
    // Check if validation layers are available
    bool checkValidationLayerSupport();
    
    // Get required instance extensions
    std::vector<const char*> getRequiredExtensions();
    
    // Debug callback for validation layers
    VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
        VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
        VkDebugUtilsMessageTypeFlagsEXT messageType,
        const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
        void* pUserData);
    
    // Create debug messenger
    VkResult CreateDebugUtilsMessengerEXT(VkInstance instance, 
                                        const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo,
                                        const VkAllocationCallbacks* pAllocator,
                                        VkDebugUtilsMessengerEXT* pDebugMessenger);
    
    // Destroy debug messenger
    void DestroyDebugUtilsMessengerEXT(VkInstance instance,
                                     VkDebugUtilsMessengerEXT debugMessenger,
                                     const VkAllocationCallbacks* pAllocator);
    
    // Find queue families
    struct QueueFamilyIndices {
        uint32_t graphicsFamily = UINT32_MAX;
        uint32_t presentFamily = UINT32_MAX;
        
        bool isComplete() const {
            return graphicsFamily != UINT32_MAX && presentFamily != UINT32_MAX;
        }
    };
    
    QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device, VkSurfaceKHR surface);
    
    // Check device extension support
    bool checkDeviceExtensionSupport(VkPhysicalDevice device);
    
    // Check if device is suitable
    bool isDeviceSuitable(VkPhysicalDevice device, VkSurfaceKHR surface);
    
    // Find best physical device
    VkPhysicalDevice pickPhysicalDevice(VkInstance instance, VkSurfaceKHR surface);
    
    // Create logical device
    VkDevice createLogicalDevice(VkPhysicalDevice physicalDevice, 
                               const QueueFamilyIndices& indices);
    
    // Create swapchain
    VkSwapchainKHR createSwapchain(VkDevice device, VkPhysicalDevice physicalDevice,
                                  VkSurfaceKHR surface, const QueueFamilyIndices& indices,
                                  uint32_t width, uint32_t height,
                                  VkFormat& format, VkExtent2D& extent);
    
    // Get swapchain images
    std::vector<VkImage> getSwapchainImages(VkDevice device, VkSwapchainKHR swapchain);
    
    // Create image views
    std::vector<VkImageView> createImageViews(VkDevice device, 
                                            const std::vector<VkImage>& images,
                                            VkFormat format);
    
    // Read shader file
    std::vector<char> readFile(const std::string& filename);
    
    // Create shader module
    VkShaderModule createShaderModule(VkDevice device, const std::vector<char>& code);
    
    // Find memory type
    uint32_t findMemoryType(VkPhysicalDevice physicalDevice, uint32_t typeFilter, 
                           VkMemoryPropertyFlags properties);
    
    // Create buffer
    VkBuffer createBuffer(VkDevice device, VkDeviceSize size, VkBufferUsageFlags usage);
    
    // Allocate buffer memory
    VkDeviceMemory allocateBufferMemory(VkDevice device, VkPhysicalDevice physicalDevice,
                                       VkBuffer buffer, VkMemoryPropertyFlags properties);
    
    // Create image
    VkImage createImage(VkDevice device, uint32_t width, uint32_t height, VkFormat format,
                       VkImageTiling tiling, VkImageUsageFlags usage);
    
    // Allocate image memory
    VkDeviceMemory allocateImageMemory(VkDevice device, VkPhysicalDevice physicalDevice,
                                      VkImage image, VkMemoryPropertyFlags properties);
    
    // Create image view
    VkImageView createImageView(VkDevice device, VkImage image, VkFormat format,
                               VkImageAspectFlags aspectFlags);
    
    // Create sampler
    VkSampler createSampler(VkDevice device);
    
    // Begin single time commands
    VkCommandBuffer beginSingleTimeCommands(VkDevice device, VkCommandPool commandPool);
    
    // End single time commands
    void endSingleTimeCommands(VkDevice device, VkCommandPool commandPool, 
                              VkQueue queue, VkCommandBuffer commandBuffer);
    
    // Copy buffer
    void copyBuffer(VkDevice device, VkCommandPool commandPool, VkQueue queue,
                   VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size);
    
    // Transition image layout
    void transitionImageLayout(VkDevice device, VkCommandPool commandPool, VkQueue queue,
                             VkImage image, VkFormat format, VkImageLayout oldLayout, 
                             VkImageLayout newLayout);
    
    // Copy buffer to image
    void copyBufferToImage(VkDevice device, VkCommandPool commandPool, VkQueue queue,
                          VkBuffer buffer, VkImage image, uint32_t width, uint32_t height);
    
    // Find supported format
    VkFormat findSupportedFormat(VkPhysicalDevice physicalDevice,
                                const std::vector<VkFormat>& candidates,
                                VkImageTiling tiling, VkFormatFeatureFlags features);
    
    // Find depth format
    VkFormat findDepthFormat(VkPhysicalDevice physicalDevice);
    
    // Check if format has stencil component
    bool hasStencilComponent(VkFormat format);
    
    // Create command pool
    VkCommandPool createCommandPool(VkDevice device, uint32_t queueFamilyIndex);
    
    // Create command buffers
    std::vector<VkCommandBuffer> createCommandBuffers(VkDevice device, VkCommandPool commandPool,
                                                     uint32_t count);
    
    // Create semaphore
    VkSemaphore createSemaphore(VkDevice device);
    
    // Create fence
    VkFence createFence(VkDevice device, VkFenceCreateFlags flags = 0);
    
    // Create descriptor set layout
    VkDescriptorSetLayout createDescriptorSetLayout(VkDevice device,
                                                   const std::vector<VkDescriptorSetLayoutBinding>& bindings);
    
    // Create descriptor pool
    VkDescriptorPool createDescriptorPool(VkDevice device, uint32_t maxSets,
                                         const std::vector<VkDescriptorPoolSize>& poolSizes);
    
    // Allocate descriptor sets
    std::vector<VkDescriptorSet> allocateDescriptorSets(VkDevice device, VkDescriptorPool pool,
                                                       VkDescriptorSetLayout layout, uint32_t count);
    
    // Update descriptor set
    void updateDescriptorSet(VkDevice device, VkDescriptorSet descriptorSet,
                           const std::vector<VkWriteDescriptorSet>& descriptorWrites);
    
    // Create render pass
    VkRenderPass createRenderPass(VkDevice device, VkFormat colorFormat, VkFormat depthFormat);
    
    // Create graphics pipeline
    VkPipeline createGraphicsPipeline(VkDevice device, VkPipelineLayout layout,
                                    VkRenderPass renderPass, VkShaderModule vertexShader,
                                    VkShaderModule fragmentShader, VkExtent2D extent);
    
    // Create framebuffers
    std::vector<VkFramebuffer> createFramebuffers(VkDevice device, VkRenderPass renderPass,
                                                 const std::vector<VkImageView>& imageViews,
                                                 VkImageView depthImageView, VkExtent2D extent);
    
    // Create uniform buffer
    VkBuffer createUniformBuffer(VkDevice device, VkDeviceSize size);
    
    // Map memory
    void* mapMemory(VkDevice device, VkDeviceMemory memory, VkDeviceSize offset, VkDeviceSize size);
    
    // Unmap memory
    void unmapMemory(VkDevice device, VkDeviceMemory memory);
    
    // Flush memory
    void flushMemory(VkDevice device, VkDeviceMemory memory, VkDeviceSize offset, VkDeviceSize size);
    
    // Create instance
    VkInstance createInstance(const std::vector<const char*>& extensions);
    
    // Create surface
    VkSurfaceKHR createSurface(VkInstance instance, void* window);
    
    // Get swapchain capabilities
    VkSurfaceCapabilitiesKHR getSwapchainCapabilities(VkPhysicalDevice device, VkSurfaceKHR surface);
    
    // Get swapchain formats
    std::vector<VkSurfaceFormatKHR> getSwapchainFormats(VkPhysicalDevice device, VkSurfaceKHR surface);
    
    // Get swapchain present modes
    std::vector<VkPresentModeKHR> getSwapchainPresentModes(VkPhysicalDevice device, VkSurfaceKHR surface);
    
    // Choose swapchain surface format
    VkSurfaceFormatKHR chooseSwapchainSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats);
    
    // Choose swapchain present mode
    VkPresentModeKHR chooseSwapchainPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes);
    
    // Choose swapchain extent
    VkExtent2D chooseSwapchainExtent(const VkSurfaceCapabilitiesKHR& capabilities, uint32_t width, uint32_t height);
}

#endif // VULKANUTILS_H
