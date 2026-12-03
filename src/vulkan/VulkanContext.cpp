#include "vulkan/VulkanContext.hpp"

#include <algorithm>
#include <iostream>
#include <vector>

namespace wawe {

VulkanContext::~VulkanContext() {
    shutdown();
}

bool VulkanContext::initialize() {
    return createInstance() && selectPhysicalDevice() && createLogicalDevice();
}

bool VulkanContext::createInstance() {
    VkApplicationInfo appInfo{VK_STRUCTURE_TYPE_APPLICATION_INFO};
    appInfo.pApplicationName = "WaweSS 5";
    appInfo.applicationVersion = VK_MAKE_API_VERSION(0, 0, 1, 0);
    appInfo.pEngineName = "WaweSS Core";
    appInfo.engineVersion = VK_MAKE_API_VERSION(0, 0, 1, 0);
    appInfo.apiVersion = VK_API_VERSION_1_1;

    VkInstanceCreateInfo createInfo{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    createInfo.pApplicationInfo = &appInfo;

    const VkResult result = vkCreateInstance(&createInfo, nullptr, &instance_);
    if (result != VK_SUCCESS) {
        std::cerr << "[VULKAN] vkCreateInstance failed: " << result << '\n';
        return false;
    }
    return true;
}

bool VulkanContext::selectPhysicalDevice() {
    std::uint32_t count = 0;
    if (vkEnumeratePhysicalDevices(instance_, &count, nullptr) != VK_SUCCESS || count == 0) {
        std::cerr << "[VULKAN] No Vulkan-compatible GPU found.\n";
        return false;
    }

    std::vector<VkPhysicalDevice> devices(count);
    if (vkEnumeratePhysicalDevices(instance_, &count, devices.data()) != VK_SUCCESS) {
        return false;
    }

    int bestScore = -1;
    for (VkPhysicalDevice candidate : devices) {
        VkPhysicalDeviceProperties props{};
        vkGetPhysicalDeviceProperties(candidate, &props);

        std::uint32_t familyCount = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(candidate, &familyCount, nullptr);
        std::vector<VkQueueFamilyProperties> families(familyCount);
        vkGetPhysicalDeviceQueueFamilyProperties(candidate, &familyCount, families.data());

        for (std::uint32_t i = 0; i < familyCount; ++i) {
            if ((families[i].queueFlags & VK_QUEUE_COMPUTE_BIT) == 0) {
                continue;
            }

            int score = 1;
            if (props.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) score += 100;
            if (props.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU) score += 20;
            if ((families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0) score += 5;

            if (score > bestScore) {
                bestScore = score;
                physicalDevice_ = candidate;
                properties_ = props;
                computeQueueFamily_ = i;
            }
        }
    }

    if (physicalDevice_ == VK_NULL_HANDLE) {
        std::cerr << "[VULKAN] No compute-capable queue found.\n";
        return false;
    }
    return true;
}

bool VulkanContext::createLogicalDevice() {
    constexpr float priority = 1.0f;
    VkDeviceQueueCreateInfo queueInfo{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
    queueInfo.queueFamilyIndex = computeQueueFamily_;
    queueInfo.queueCount = 1;
    queueInfo.pQueuePriorities = &priority;

    VkPhysicalDeviceFeatures features{};
    VkDeviceCreateInfo deviceInfo{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
    deviceInfo.queueCreateInfoCount = 1;
    deviceInfo.pQueueCreateInfos = &queueInfo;
    deviceInfo.pEnabledFeatures = &features;

    const VkResult result = vkCreateDevice(physicalDevice_, &deviceInfo, nullptr, &device_);
    if (result != VK_SUCCESS) {
        std::cerr << "[VULKAN] vkCreateDevice failed: " << result << '\n';
        return false;
    }

    vkGetDeviceQueue(device_, computeQueueFamily_, 0, &computeQueue_);
    return computeQueue_ != VK_NULL_HANDLE;
}

void VulkanContext::printDeviceInfo() const {
    std::cout << "[VULKAN] Selected device: " << properties_.deviceName << '\n'
              << "[VULKAN] API version: "
              << VK_VERSION_MAJOR(properties_.apiVersion) << '.'
              << VK_VERSION_MINOR(properties_.apiVersion) << '.'
              << VK_VERSION_PATCH(properties_.apiVersion) << '\n'
              << "[VULKAN] Driver version: " << properties_.driverVersion << '\n'
              << "[VULKAN] Vendor ID: 0x" << std::hex << properties_.vendorID
              << ", Device ID: 0x" << properties_.deviceID << std::dec << '\n'
              << "[VULKAN] Compute queue family: " << computeQueueFamily_ << '\n';
}

void VulkanContext::shutdown() {
    if (device_ != VK_NULL_HANDLE) {
        vkDeviceWaitIdle(device_);
        vkDestroyDevice(device_, nullptr);
        device_ = VK_NULL_HANDLE;
    }
    if (instance_ != VK_NULL_HANDLE) {
        vkDestroyInstance(instance_, nullptr);
        instance_ = VK_NULL_HANDLE;
    }
}

} // namespace wawe
