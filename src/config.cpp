#include "config.h"
#include "XPLMUtilities.h"
#include "XPLMPlanes.h"
#include "constants.h"

#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstring>

static std::string trim(const std::string& s)
{
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

bool Config::load_config(const std::string& aircraft_id)
{
    using namespace systemoverride::constants;

    _aircraft_id = aircraft_id;
    _overrides.clear();

    std::string config_file = get_config_file_path();
    std::ifstream file(config_file);

    if (!file.is_open()) {
        std::string log_msg = "SystemOverride: Config file not found: " + config_file +
                              " (users must create manually)\n";
        XPLMDebugString(log_msg.c_str());
        return true; // Don't auto-create - users must create files manually
    }

    std::string line;
    int line_number = 0;

    while (std::getline(file, line)) {
        line_number++;

        // Bounds checking: prevent extremely long lines from causing issues
        if (line.length() > MAX_LINE_LENGTH) {
            std::string error_msg = "SystemOverride: Line " + std::to_string(line_number) +
                                  " exceeds maximum length (" +
                                  std::to_string(MAX_LINE_LENGTH) +
                                  " characters), skipping\n";
            XPLMDebugString(error_msg.c_str());
            continue;
        }

        std::string trimmed = trim(line);

        // Skip empty lines and comments
        if (trimmed.empty() || trimmed[0] == '#') {
            continue;
        }

        // Format: "dataref_name=value"
        size_t equals_pos = trimmed.find('=');

        if (equals_pos == std::string::npos) {
            std::string truncated_line = trimmed.length() > 100 ?
                                         trimmed.substr(0, 100) + "..." : trimmed;
            std::string error_msg = "SystemOverride: Invalid line format at line " +
                                  std::to_string(line_number) +
                                  ": " + truncated_line + "\n";
            XPLMDebugString(error_msg.c_str());
            continue;
        }

        std::string dataref_name = trim(trimmed.substr(0, equals_pos));
        std::string value = trim(trimmed.substr(equals_pos + 1));

        if (dataref_name.empty()) {
            std::string error_msg = "SystemOverride: Empty dataref name at line " +
                                  std::to_string(line_number) + "\n";
            XPLMDebugString(error_msg.c_str());
            continue;
        }

        if (dataref_name.length() > MAX_DATAREF_NAME_LENGTH) {
            std::string error_msg = "SystemOverride: Dataref name too long at line " +
                                  std::to_string(line_number) + "\n";
            XPLMDebugString(error_msg.c_str());
            continue;
        }

        if (value.length() > MAX_VALUE_LENGTH) {
            std::string error_msg = "SystemOverride: Value too long at line " +
                                  std::to_string(line_number) + "\n";
            XPLMDebugString(error_msg.c_str());
            continue;
        }

        // Prevent excessive overrides (DOS protection)
        if (_overrides.size() >= MAX_OVERRIDES) {
            std::string error_msg = "SystemOverride: Maximum number of overrides (" +
                                  std::to_string(MAX_OVERRIDES) + ") reached at line " +
                                  std::to_string(line_number) +
                                  ", ignoring remaining entries\n";
            XPLMDebugString(error_msg.c_str());
            break;
        }

        _overrides.emplace_back(dataref_name, value);
    }

    std::string log_msg = "SystemOverride: Loaded " + std::to_string(_overrides.size()) +
                          " overrides from " + config_file + "\n";
    XPLMDebugString(log_msg.c_str());

    return true;
}

std::string Config::get_aircraft_directory() const
{
    using namespace systemoverride::constants;

    char filename[XPLANE_PATH_BUFFER_SIZE];
    char path[XPLANE_PATH_BUFFER_SIZE];
    XPLMGetNthAircraftModel(0, filename, path);

    std::string aircraft_path(path);
    if (!aircraft_path.empty()) {
        size_t last_slash = aircraft_path.find_last_of("/\\");
        if (last_slash != std::string::npos) {
            aircraft_path = aircraft_path.substr(0, last_slash);
        }
    }
    return aircraft_path;
}

std::string Config::get_config_file_path() const
{
    return get_aircraft_directory() + "/SystemOverride.cfg";
}
