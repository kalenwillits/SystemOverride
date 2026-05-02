#include "XPLMPlugin.h"
#include "XPLMUtilities.h"
#include "XPLMMenus.h"
#include "XPLMDataAccess.h"

#include "config.h"
#include "constants.h"

#include <string>
#include <vector>
#include <cstring>

static XPLMMenuID g_menu_id = nullptr;
static XPLMMenuID g_submenu_id = nullptr;
static int g_menu_item_id = -1;
static Config g_config;

static XPLMDataRef g_aircraft_icao_ref = nullptr;

static void menu_handler(void*, void* item_ref);
static void load_aircraft_config();
static void apply_overrides();
static void apply_override(const OverrideEntry& entry);

PLUGIN_API int XPluginStart(char* out_name, char* out_sig, char* out_desc)
{
    using namespace systemoverride::constants;

    std::string name = "SystemOverride";
    std::string sig = "systemoverride.plugin";
    std::string desc = "Aircraft-specific dataref override plugin for X-Plane";

    // Safely copy strings with proper null termination
    std::strncpy(out_name, name.c_str(), XPLANE_STRING_BUFFER_SIZE - 1);
    std::strncpy(out_sig, sig.c_str(), XPLANE_STRING_BUFFER_SIZE - 1);
    std::strncpy(out_desc, desc.c_str(), XPLANE_STRING_BUFFER_SIZE - 1);
    out_name[XPLANE_STRING_BUFFER_SIZE - 1] = '\0';
    out_sig[XPLANE_STRING_BUFFER_SIZE - 1] = '\0';
    out_desc[XPLANE_STRING_BUFFER_SIZE - 1] = '\0';

    // X-Plane 12: Use acf_ICAO instead of deprecated acf_filename
    g_aircraft_icao_ref = XPLMFindDataRef("sim/aircraft/view/acf_ICAO");
    if (!g_aircraft_icao_ref) {
        XPLMDebugString("SystemOverride: ERROR - Could not find aircraft ICAO dataref\n");
        return 0;
    }

    g_menu_id = XPLMFindPluginsMenu();
    if (g_menu_id) {
        g_menu_item_id = XPLMAppendMenuItem(g_menu_id, "SystemOverride", nullptr, 1);
        g_submenu_id = XPLMCreateMenu("SystemOverride", g_menu_id, g_menu_item_id,
                                      menu_handler, nullptr);
        XPLMAppendMenuItem(g_submenu_id, "Reload Configuration",
                           reinterpret_cast<void*>(MENU_RELOAD_CONFIG), 1);
    }

    XPLMDebugString("SystemOverride: Plugin started successfully\n");
    return 1;
}

PLUGIN_API void XPluginStop(void)
{
    XPLMDebugString("SystemOverride: Plugin stopped\n");
}

PLUGIN_API int XPluginEnable(void)
{
    load_aircraft_config();
    return 1;
}

PLUGIN_API void XPluginDisable(void)
{
}

PLUGIN_API void XPluginReceiveMessage(XPLMPluginID, int msg, void*)
{
    if (msg == XPLM_MSG_PLANE_LOADED) {
        load_aircraft_config();
    }
}

static void load_aircraft_config()
{
    using namespace systemoverride::constants;

    std::string aircraft_icao(XPLANE_PATH_BUFFER_SIZE, '\0');
    XPLMGetDatab(g_aircraft_icao_ref, &aircraft_icao[0], 0,
                 static_cast<int>(aircraft_icao.size()));
    aircraft_icao.resize(std::strlen(aircraft_icao.c_str())); // Trim to actual length

    std::string log_msg = "SystemOverride: Loading config for aircraft: " +
                          aircraft_icao + "\n";
    XPLMDebugString(log_msg.c_str());

    g_config.load_config(aircraft_icao);
    apply_overrides();
}

static void apply_overrides()
{
    const auto& overrides = g_config.get_overrides();

    int applied = 0;
    int failed = 0;

    for (const auto& entry : overrides) {
        XPLMDataRef ref = XPLMFindDataRef(entry.dataref_name.c_str());
        if (!ref) {
            std::string error_msg = "SystemOverride: Dataref not found: " +
                                  entry.dataref_name + "\n";
            XPLMDebugString(error_msg.c_str());
            failed++;
            continue;
        }

        if (!XPLMCanWriteDataRef(ref)) {
            std::string error_msg = "SystemOverride: Dataref is not writable: " +
                                  entry.dataref_name + "\n";
            XPLMDebugString(error_msg.c_str());
            failed++;
            continue;
        }

        apply_override(entry);
        applied++;
    }

    std::string log_msg = "SystemOverride: Applied " + std::to_string(applied) +
                          " overrides (" + std::to_string(failed) + " failed)\n";
    XPLMDebugString(log_msg.c_str());
}

static void apply_override(const OverrideEntry& entry)
{
    XPLMDataRef ref = XPLMFindDataRef(entry.dataref_name.c_str());
    if (!ref) {
        return;
    }

    XPLMDataTypeID types = XPLMGetDataRefTypes(ref);

    // Choose preferred numeric type based on value formatting:
    // values containing '.', 'e', or 'E' prefer float/double parsing
    bool prefer_float = entry.raw_value.find_first_of(".eE") != std::string::npos;

    auto try_int = [&]() -> bool {
        if (!(types & xplmType_Int)) return false;
        try {
            size_t consumed = 0;
            int value = std::stoi(entry.raw_value, &consumed);
            if (consumed != entry.raw_value.size()) return false;
            XPLMSetDatai(ref, value);
            std::string log_msg = "SystemOverride: Set int " + entry.dataref_name +
                                  "=" + std::to_string(value) + "\n";
            XPLMDebugString(log_msg.c_str());
            return true;
        } catch (const std::exception&) {
            return false;
        }
    };

    auto try_float = [&]() -> bool {
        if (!(types & xplmType_Float)) return false;
        try {
            size_t consumed = 0;
            float value = std::stof(entry.raw_value, &consumed);
            if (consumed != entry.raw_value.size()) return false;
            XPLMSetDataf(ref, value);
            std::string log_msg = "SystemOverride: Set float " + entry.dataref_name +
                                  "=" + std::to_string(value) + "\n";
            XPLMDebugString(log_msg.c_str());
            return true;
        } catch (const std::exception&) {
            return false;
        }
    };

    auto try_double = [&]() -> bool {
        if (!(types & xplmType_Double)) return false;
        try {
            size_t consumed = 0;
            double value = std::stod(entry.raw_value, &consumed);
            if (consumed != entry.raw_value.size()) return false;
            XPLMSetDatad(ref, value);
            std::string log_msg = "SystemOverride: Set double " + entry.dataref_name +
                                  "=" + std::to_string(value) + "\n";
            XPLMDebugString(log_msg.c_str());
            return true;
        } catch (const std::exception&) {
            return false;
        }
    };

    auto try_data = [&]() -> bool {
        if (!(types & xplmType_Data)) return false;
        XPLMSetDatab(ref,
                     const_cast<char*>(entry.raw_value.data()),
                     0,
                     static_cast<int>(entry.raw_value.size()));
        std::string log_msg = "SystemOverride: Set data " + entry.dataref_name +
                              "=" + entry.raw_value + "\n";
        XPLMDebugString(log_msg.c_str());
        return true;
    };

    bool success = false;
    if (prefer_float) {
        success = try_float() || try_double() || try_int() || try_data();
    } else {
        success = try_int() || try_float() || try_double() || try_data();
    }

    if (!success) {
        std::string error_msg = "SystemOverride: Failed to write dataref " +
                              entry.dataref_name + "=" + entry.raw_value +
                              " (incompatible type or invalid value)\n";
        XPLMDebugString(error_msg.c_str());
    }
}

static void menu_handler(void*, void* item_ref)
{
    using namespace systemoverride::constants;

    intptr_t item = reinterpret_cast<intptr_t>(item_ref);

    switch (item) {
        case MENU_RELOAD_CONFIG:
            XPLMDebugString("SystemOverride: Reloading configuration for current aircraft\n");
            load_aircraft_config();
            XPLMDebugString("SystemOverride: Configuration reloaded successfully\n");
            break;
    }
}
