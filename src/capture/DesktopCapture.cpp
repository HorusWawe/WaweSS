#include "capture/DesktopCapture.hpp"

namespace wawe {
bool DesktopCapture::initialize() {
    // TODO: implement Windows Graphics Capture / Desktop Duplication backend.
    return false;
}

std::string DesktopCapture::status() const {
    return "Not implemented: desktop capture backend";
}
} // namespace wawe
