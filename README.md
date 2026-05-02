# SystemOverride - X-Plane 12 Dataref Override Plugin

An X-Plane 12 plugin that writes user-specified values to X-Plane datarefs on aircraft load. Define overrides in a simple per-aircraft `SystemOverride.cfg` file and the plugin will apply them automatically every time the aircraft is loaded.

## Features

- **Per-Aircraft Overrides**: Loads `SystemOverride.cfg` from the aircraft's folder
- **Automatic Application**: Overrides are applied when the aircraft is loaded
- **Multi-Type Support**: Writes int, float, double, and string (data) datarefs
- **Plain-Text Configuration**: Simple `dataref=value` format for easy editing and sharing
- **Reload Without Restart**: Use Plugins → SystemOverride → Reload Configuration to pick up edits live
- **Cross-Platform**: Supports Windows, macOS, and Linux

## How It Works

1. **Setup**: You create a `SystemOverride.cfg` file in your aircraft's folder (the same folder as the `.acf` file)
2. **Format**: Each line is a `dataref_name=value` pair
3. **Trigger**: The plugin reads the file and writes each value to the corresponding X-Plane dataref every time the aircraft is loaded
4. **Reload**: Edit the file at any time and use the "Reload Configuration" menu to re-apply

## Installation

1. **Download** the appropriate package for your platform:
   - **Windows**: `systemoverride-windows.zip`
   - **macOS**: `systemoverride-macos.zip` (Universal binary)
   - **Linux**: `systemoverride-linux.zip`

2. **Extract** the downloaded file

3. **Install** by copying the entire `SystemOverride` folder to:
   ```
   X-Plane 12/Resources/plugins/
   ```

4. **Restart** X-Plane

The final plugin path should be one of:
- Linux: `X-Plane 12/Resources/plugins/SystemOverride/lin.xpl`
- macOS: `X-Plane 12/Resources/plugins/SystemOverride/mac.xpl`
- Windows: `X-Plane 12/Resources/plugins/SystemOverride/win.xpl`

## Usage

### Step 1: Create a Configuration File

Place a file named `SystemOverride.cfg` in the aircraft's folder (the directory containing the aircraft's `.acf` file).

**Configuration File Location:**
```
X-Plane 12/Aircraft/<your-aircraft>/SystemOverride.cfg
```

### Step 2: Define Overrides

**File Format:**
```
<dataref_name>=<value>
```

- One override per line
- Lines starting with `#` are treated as comments
- Empty lines are ignored
- Whitespace around the `=` and the dataref/value is trimmed

**Example Configuration File** (`SystemOverride.cfg`):
```
# SystemOverride configuration
# Format: <dataref>=<value>

# Disable the built-in stability protection so an external sim can drive it
sim/operation/override/override_esp=1

# Override the autopilot heading hold so the aircraft does not fight you
sim/operation/override/override_autopilot=1

# Set a float value
sim/cockpit2/controls/parking_brake_ratio=1.0
```

### Step 3: Load Your Aircraft

When you load the aircraft in X-Plane, SystemOverride automatically reads the file and writes each value to the matching dataref.

To re-apply changes after editing, use:
```
Plugins → SystemOverride → Reload Configuration
```

## Value Types

SystemOverride detects the dataref's type and writes the value accordingly:

| Dataref Type | Example | Notes |
|--------------|---------|-------|
| `int`        | `1`, `0`, `-3` | Integer values |
| `float`      | `0.5`, `1.25`, `1e-3` | Decimal or exponent notation |
| `double`     | `3.14159265358979` | Same syntax as float, higher precision |
| `data`       | `MyAircraft` | Written as raw bytes (use for string datarefs) |

If a dataref supports more than one type, SystemOverride picks the most natural match for the value:
- Values that look like integers (`1`, `42`) prefer `int`
- Values containing `.`, `e`, or `E` (`1.5`, `1e-3`) prefer `float`/`double`

## Finding X-Plane Datarefs

To find available datarefs for your overrides:

1. **In X-Plane**: Open Developer → DataRef Browser
2. **Search** for datarefs by category (e.g., `override`, `autopilot`, `engines`)
3. **Use the exact dataref name** in your configuration file

**Common Override Categories:**
- `sim/operation/override/` - Master override switches for X-Plane systems
- `sim/cockpit2/` - Cockpit instruments and switches
- `sim/aircraft/` - Aircraft-level configuration
- `sim/flightmodel/` - Flight model state

## Per-Aircraft Configurations

Each aircraft has its own `SystemOverride.cfg` file in its own folder, so overrides only apply when that specific aircraft is loaded.

This means:
- Different aircraft can have different overrides
- Removing the file disables all overrides for that aircraft
- Sharing is as simple as sharing the `.cfg` file alongside the aircraft

## Troubleshooting

### Plugin Not Loading
- **Check** X-Plane's `Log.txt` for `SystemOverride:` messages
- **Verify** the plugin file is at `X-Plane 12/Resources/plugins/SystemOverride/<platform>.xpl`
- **Ensure** you have the correct architecture (64-bit)

### Overrides Not Applied
- **Check** the dataref name in `Log.txt` (typos are the most common issue)
- **Verify** the dataref is writable (some datarefs are read-only — `Log.txt` will say so)
- **Confirm** the file is named exactly `SystemOverride.cfg` and lives in the aircraft folder
- **Reload** with Plugins → SystemOverride → Reload Configuration after edits

### Configuration File Issues
- **Location**: File must be in the aircraft's folder (same dir as the `.acf`)
- **Filename**: Must be exactly `SystemOverride.cfg`
- **Format**: Use `dataref=value` (one per line), `#` for comments
- **Whitespace**: Trimmed automatically around both sides of `=`

## Menu Options

The plugin adds a "SystemOverride" menu to X-Plane's Plugins menu with:

- **Reload Configuration**: Re-reads `SystemOverride.cfg` for the current aircraft and re-applies the overrides without restarting X-Plane

Use this when you edit the configuration file and want to test changes immediately.

## Configuration File Sharing

Configuration files are simple text files that can be easily shared:

1. **Export**: Copy `SystemOverride.cfg` from your aircraft's folder
2. **Share**: Send the file to other users
3. **Import**: Other users place it in the same aircraft's folder

This makes it easy to share dataref override profiles within communities or flight simulation groups.

## Tips and Best Practices

### Override Strategy
- **Start small**: Apply one or two overrides at a time to confirm behavior
- **Document with comments**: Use `#` comments to explain why each override exists
- **Group by system**: Order entries by aircraft system (engines, autopilot, etc.)

### Testing New Overrides
1. **Edit** the `SystemOverride.cfg` file in the aircraft folder
2. **Reload** via Plugins → SystemOverride → Reload Configuration
3. **Check logs**: Monitor X-Plane's `Log.txt` for `SystemOverride:` messages
4. **Verify in DataRef Browser**: Confirm the dataref now holds the expected value

## Support

For issues and questions:
1. **Check** the troubleshooting section above
2. **Review** X-Plane's `Log.txt` for `SystemOverride:` error messages
3. **Verify** the dataref name with the X-Plane DataRef Browser
4. **Test** with a single, well-known override (e.g. `sim/operation/override/override_esp=1`) first

This plugin provides a simple, file-based way to apply per-aircraft dataref overrides every time you load an aircraft, making it easy to integrate X-Plane with external simulators and customize aircraft behavior on a per-airframe basis.
# SystemOverride
