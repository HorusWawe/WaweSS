#pragma once

#include <chrono>
#include <cstdint>

namespace wawe {
class FrameTime {
public:
    using Clock = std::chrono::steady_clock;

    void begin() noexcept { start_ = Clock::now(); }
    double endMilliseconds() noexcept {
        const auto end = Clock::now();
        return std::chrono::duration<double, std::milli>(end - start_).count();
    }

private:
    Clock::time_point start_{};
};
} // namespace wawe
