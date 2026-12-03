cmake_minimum_required(VERSION 3.24)
project(WaweSS VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Vulkan REQUIRED)

add_executable(WaweSS
    src/main.cpp
    src/core/Engine.cpp
    src/vulkan/VulkanContext.cpp
    src/performance/FrameTime.cpp
    src/capture/DesktopCapture.cpp
    src/upscaler/Upscaler.cpp
    src/framegen/FrameGenerator.cpp
)

target_include_directories(WaweSS PRIVATE src)
target_link_libraries(WaweSS PRIVATE Vulkan::Vulkan)
target_compile_definitions(WaweSS PRIVATE
    WAWE_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    WAWE_VERSION_MINOR=${PROJECT_VERSION_MINOR}
)

if(MSVC)
    target_compile_options(WaweSS PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(WaweSS PRIVATE -Wall -Wextra -Wpedantic)
endif()

set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT WaweSS)
