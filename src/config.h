#pragma once

#include <string>
#include <vector>

struct OverrideEntry {
    std::string dataref_name;
    std::string raw_value;

    OverrideEntry() = default;
    OverrideEntry(const std::string& name, const std::string& value)
        : dataref_name(name), raw_value(value) {}
};

class Config {
public:
    Config() = default;
    ~Config() = default;

    bool load_config(const std::string& aircraft_id);

    const std::vector<OverrideEntry>& get_overrides() const { return _overrides; }

    const std::string& get_aircraft_id() const { return _aircraft_id; }

    std::string get_config_file_path() const;

private:
    std::string _aircraft_id;
    std::vector<OverrideEntry> _overrides;

    std::string get_aircraft_directory() const;
};
