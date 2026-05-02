#pragma once

#include <cstddef>

// SystemOverride Plugin Constants

namespace systemoverride {
namespace constants {

// Buffer sizes
constexpr size_t XPLANE_PATH_BUFFER_SIZE = 512;   // X-Plane system path buffer size
constexpr size_t XPLANE_STRING_BUFFER_SIZE = 256; // X-Plane plugin string buffers

// Parsing limits (DOS protection)
constexpr size_t MAX_LINE_LENGTH = 2048;
constexpr size_t MAX_OVERRIDES = 1000;
constexpr size_t MAX_DATAREF_NAME_LENGTH = 256;
constexpr size_t MAX_VALUE_LENGTH = 1024;

// Menu item IDs
enum MenuItems {
    MENU_RELOAD_CONFIG = 3000
};

} // namespace constants
} // namespace systemoverride
