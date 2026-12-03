#pragma once

#include <string>

namespace wawe {
class DesktopCapture {
public:
    bool initialize();
    std::string status() const;
};
} // namespace wawe
