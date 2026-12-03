#pragma once

#define VK_NO_PROTOTYPES 0
#include <vulkan/vulkan.h>

#include <string>
#include <vector>

namespace wawe {
class VulkanContext {
public:
    VulkanContext() = default;
    ~VulkanContext();

    VulkanContext(const VulkanContext&) = delete;
    VulkanContext& operator=(const VulkanContext&) = delete;

    bool initialize();
    void printDeviceInfo() const;

private:
    struct Candidate {
        VkPhysicalDevice device = VK_NULL_HANDLE;
        VkPhysicalDeviceProperties properties{};
        std::uint32_t queueFamily = 0;
    };

    VkInstance instance_ = VK_NULL_HANDLE;
    VkPhysicalDevice physicalDevice_ = VK_NULL_HANDLE;
    VkDevice device_ = VK_NULL_HANDLE;
    VkQueue computeQueue_ = VK_NULL_HANDLE;
    std::uint32_t computeQueueFamily_ = 0;
    VkPhysicalDeviceProperties properties_{};

    bool createInstance();
    bool selectPhysicalDevice();
    bool createLogicalDevice();
    void shutdown();
};
} // namespace wawe
