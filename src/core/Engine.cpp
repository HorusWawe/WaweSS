#include "core/Engine.hpp"
#include "vulkan/VulkanContext.hpp"

#include <iostream>

namespace wawe {
int Engine::run() {
    std::cout << "====================================\n"
              << "           WaweSS 5.0               \n"
              << "   Universal Graphics Research      \n"
              << "====================================\n\n";

    VulkanContext context;
    if (!context.initialize()) {
        std::cerr << "[ERROR] Vulkan initialization failed.\n";
        return 2;
    }

    context.printDeviceInfo();

    std::cout << "\n[OK] Vulkan Core initialized.\n"
              << "[NEXT] Compute pipeline + GPU timestamp benchmark.\n";
    return 0;
}
} // namespace wawe
