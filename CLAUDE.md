# CLAUDE.md - Control-SW8 MIDI Controller

## Project Overview

**Control-SW8** is an ESP32-S3 based MIDI foot controller designed for guitar multi-effects processors. It controls devices like the Hotone Ampero, HX Stomp, and Tank-G via MIDI commands, featuring an interactive display, RGB LED feedback, and WiFi-based OTA updates.

### Hardware Platform
- **MCU**: ESP32-S3 ZERO
- **Display**: ST7789 TFT (160x128 pixels, 320x170mm effective area)
- **LEDs**: 8× WS2812B NeoPixel RGB LEDs
- **Inputs**: 8 onboard footswitches + 2 external footswitch jacks
- **Communication**:
  - MIDI via UART (31250 baud, TX: GPIO39, RX: GPIO40)
  - WiFi (for OTA updates via WiFiManager)
  - Bluetooth (currently commented out, NimBLE support)

### Key Features
- **3 preset banks** (A, B, C) with 8 presets each
- **Multiple operating modes**: Bank, Preset, Tank-G (BLE), Effects, Menu
- **MIDI MSB/LSB bank switching** for accessing 128+ presets per bank
- **Tap tempo** with global/single mode and BPM display
- **Scene/Snapshot support** for HX Stomp-style workflow
- **WiFi-based OTA update mode**
- **Persistent storage** via EEPROM (1011 bytes)
- **Button debouncing** with short/long press detection (1s/2s)

---

## Codebase Structure

### File Organization

This is an **Arduino multi-file sketch**. All `.ino` files are automatically concatenated by the Arduino build system in alphabetical order. Header files (`.h`) must be explicitly included.

```
Control-SW8/
├── Controlador_8SW_Linear_espS3_zero_USB_HX.ino  [Main entry point]
├── constantes.h                                  [Global variables & constants]
├── botoes.h                                      [Button pin definitions & debouncing]
│
├── bancos.ino          [Bank mode logic - handles 3 banks × 8 presets]
├── bluetooth.ino       [BLE connection management (Tank-G mode)]
├── comandos.ino        [MIDI command functions & mode switching]
├── Display.ino         [TFT display rendering functions]
├── eeprom.ino          [EEPROM read/write utilities]
├── efx.ino             [Effects on/off toggle management]
├── exp_tap_cenas.ino   [Expression pedal, tap tempo, scenes]
├── funcoes.ino         [Utility functions]
├── Leds.ino            [NeoPixel LED control & patterns]
└── menu.ino            [Configuration menu system]
```

### Module Responsibilities

| Module | Purpose | Key Functions |
|--------|---------|---------------|
| **Main .ino** | Setup, loop, WiFi config | `setup()`, `loop()`, `Select_AP()` |
| **constantes.h** | All global variables, MIDI mappings, EEPROM addresses | - |
| **botoes.h** | Button GPIO definitions, debouncing logic | `init_buttons()`, `load_buttons()`, `pinBtn1()`-`pinBtn10()` |
| **bancos.ino** | Bank A/B/C preset selection | `bancoA_AM()`, `bancoB_AM()`, `bancoC_AM()`, `tank_G()` |
| **comandos.ino** | MIDI TX, mode switching, EEPROM helpers | `midiProgChange()`, `midiCtrlChange()`, `updateEeprom()` |
| **Display.ino** | All TFT rendering | `imprimirLetra()`, `showOnDisplay()`, `print_bank_color()` |
| **menu.ino** | Program editing, effect assignment | `editProgram_Ampero()`, `select_efx()`, `update()`, `reset_global()` |
| **efx.ino** | Effect block on/off control | `btEFX__3_5()`, `print_pedals_3_5()` |
| **Leds.ino** | RGB LED patterns | `setPixelColor()`, `apagaLed()`, `blinkRed()` |
| **exp_tap_cenas.ino** | Tap tempo & scene snapshots | `tap_GLOBAL()`, `tap_cenas_SW8()`, `prit_cena_1()` |

---

## Operating Modes

The controller has **5 primary modes**, stored in EEPROM at address `1001`:

### 1. MODO_BANCO (0) - Bank Mode
- **Purpose**: Switch between 24 presets organized in 3 banks (A=Red, B=Green, C=Blue)
- **Navigation**:
  - Buttons 1-8: Select preset within current bank
  - Button hold (2s): Assign current MIDI preset to that button
  - External buttons 9/10: Cycle between banks A/B/C
- **LED Feedback**: Each button lights in bank color when active
- **Tap Tempo**: Button 8 can be configured as tap tempo (see `tapT` in EEPROM)

**Data Storage**:
```c
// EEPROM addresses for presets
preset_AmperoA[8]       // Bank A presets: addresses 324-331
preset_AmperoB[8]       // Bank B presets: addresses 332-339
preset_AmperoC[8]       // Bank C presets: addresses 340-347

// MSB values for bank switching
store_bank_MSB_A[8]     // addresses 350-357
store_bank_MSB_B[8]     // addresses 358-365
store_bank_MSB_C[8]     // addresses 366-373
```

### 2. MODO_PRESET (1) - Direct Preset Mode
- **Purpose**: Scroll through all 128 MIDI presets linearly
- **Navigation**:
  - Button 1/2: Previous/Next preset
  - Button 3: Cycle MSB (bank select 0-2)
- **Display**: Shows current preset number (0-127)

### 3. MODO_TANK_G (2) - Bluetooth Mode
- **Purpose**: Control Tank-G amp via BLE MIDI
- **Navigation**:
  - Button 1/2: Navigate presets (P1-A through P9-D)
  - Button 4 (hold): Toggle BLE on/off
- **Display**: Shows "P[1-9]-[A-D]" format
- **Note**: Currently uses commented-out NimBLE code

### 4. MODO_EFX (3) - Effects Mode
- **Purpose**: Toggle individual effect blocks on/off
- **Navigation**:
  - Buttons 1-8: Toggle assigned effects
  - Button 4/5 (in menu): Navigate effect assignments
  - Button hold (2s): Assign current effect to button
- **MIDI Mapping**: HX Stomp style (CC 90-97 for 8 effects)

### 5. MODO_MENU (4) - Configuration Menu
- **Menu Items**:
  0. **Edit Programs**: Assign MIDI presets to bank buttons
  1. **Save Effects**: Assign effect CCs to buttons
  2. **Update**: Enter WiFi config mode for OTA
  3. **Reset Global**: Clear all EEPROM data
  4. **Exit**: Return to previous mode

**Accessing Menu**: Long press button 1 (2s) in most modes

---

## Hardware Pin Configuration

### ESP32-S3 ZERO Pin Assignments

```c
// Footswitches (Internal)
Btn1  = GPIO1    // Footswitch 1
Btn2  = GPIO2    // Footswitch 2
Btn3  = GPIO3    // Footswitch 3
Btn4  = GPIO4    // Footswitch 4
Btn5  = GPIO5    // Footswitch 5
Btn6  = GPIO6    // Footswitch 6
Btn7  = GPIO17   // Footswitch 7
Btn8  = GPIO18   // Footswitch 8

// External Footswitches
Btn9  = GPIO45   // External jack 1 (Bank/Mode navigation)
Btn10 = GPIO42   // External jack 2 (Bank/Mode navigation)

// ST7789 Display (SPI)
TFT_SCLK = GPIO15  // SPI Clock
TFT_MOSI = GPIO16  // SPI Data
TFT_CS   = GPIO9   // Chip Select
TFT_DC   = GPIO8   // Data/Command
TFT_RST  = GPIO7   // Reset

// NeoPixel LEDs
NEOPIXEL_PIN = GPIO14  // WS2812B data (8 LEDs)

// MIDI UART
MIDI_TX = GPIO39  // MIDI OUT (31250 baud)
MIDI_RX = GPIO40  // MIDI IN  (31250 baud)
```

### Button Behavior

All buttons use **active-low with internal pullups**. The debouncing system in `botoes.h` returns:
- `0` = No action
- `1` = Short press detected (button released before timeout)
- `2` = Long press detected (button held for `tempoReset` duration)

**Timing Constants** (botoes.h):
```c
tempoDebounce = 50ms   // Debounce delay
tempoReset1 = 2000ms   // Long press timeout (Buttons 1-3, 5-8)
tempoReset2 = 1000ms   // Medium press timeout
tempoReset3 = 500ms    // Short timeout (Button 4)
```

---

## MIDI Implementation

### MIDI Channel
- **Default**: Channel 1 (hard-coded in `comandos.ino:79,86`)
- **EEPROM**: Channel stored at address `1` (currently unused)

### MIDI Messages

```c
// Program Change (0-127)
void midiProgChange(uint8_t preset)
// Sends: 0xC0 | channel, preset

// Control Change
void midiCtrlChange(uint8_t cc, uint8_t value)
// Sends: 0xB0 | channel, cc, value

// Common CC Usage:
CC 0 (MSB)  - Bank Select (0-2 for accessing preset banks)
CC 90-97    - HX Stomp effect toggles (0=off, 127=on)
CC 64       - HX Stomp tap tempo
CC 69       - HX Stomp scene select (0-2)
```

### MIDI Device Presets

The controller supports multiple target devices:

**HX Stomp** (current configuration):
```c
blocosEfx_AS2[] = { "B1", "B2", "B3", "B4", "B5", "B6", "B7", "B8" }
ccEfx_AS2[] = { 90, 91, 92, 93, 94, 95, 96, 97 }
```

**Ampero Mini** (commented out):
```c
// blocosEfx[] = { "FX1", "FX2", "AMP", "NR", "CAB", "EQ", "FX3", "DLY", "RVB", "TUNER" }
// ccEfx[] = { 48, 49, 50, 51, 52, 53, 54, 55, 56, 57 }
```

---

## EEPROM Memory Map

**Size**: 1011 bytes (`EEPROM_SIZE`)

### Critical Addresses

| Address | Size | Purpose | Values |
|---------|------|---------|--------|
| `1` | 1 byte | MIDI channel | 0-15 |
| `14` | 1 byte | Tap tempo enable | 0=off, 1=global, 2=scenes |
| `515` | 1 byte | Update mode flag | 0=WiFi config, 1=normal |
| `750` | 1 byte | Current PC | 0-127 |
| `751` | 1 byte | Current CC | 0-127 |
| `960` | 4 bytes | Global BPM (tap tempo) | 40-280 |
| `964` | 4 bytes | Single BPM (tap tempo) | 40-280 |
| `965` | 1 byte | Tank-G program | 1-9 |
| `970` | 1 byte | Tank-G preset | 'A'-'D' |
| `1001` | 1 byte | Current mode | 0-4 |
| `1007` | 1 byte | Effects/Scenes bank | 0-2 |
| `1009` | 1 byte | LED brightness | 0-255 |
| `1010` | 1 byte | Display rotation | 0-3 |

### Bank Data (see "Operating Modes" section for complete map)
- **324-331**: Bank A presets
- **332-339**: Bank B presets
- **340-347**: Bank C presets
- **350-357**: Bank A MSB values
- **358-365**: Bank B MSB values
- **366-373**: Bank C MSB values

### Safety Note
⚠️ **Never write to EEPROM addresses beyond 1010** to avoid corruption.

---

## Display System

### Hardware Details
- **Controller**: Adafruit ST7789 (via SPI)
- **Resolution**: 160×128 pixels (initialized as 170×320, rotated)
- **Rotation**: Configurable via EEPROM (address 1010)
  - `0` = Right-handed
  - `1` = Normal
  - `3` = Left-handed
  - `4` = Inverted

### Font System

The display uses **Adafruit GFX fonts**:
```c
#include <Fonts/FreeMonoBoldOblique12pt7b.h>  // Main titles
#include <Fonts/FreeMonoBoldOblique18pt7b.h>  // Large presets
#include <Fonts/FreeMonoBoldOblique24pt7b.h>  // Extra large
#include <Fonts/FreeSans9pt7b.h>              // Small text
#include <Fonts/FreeSans12pt7b.h>             // Medium text
```

### Color Palette

**Predefined Colors** (RGB565 format):
```c
ST77XX_BLACK, ST77XX_WHITE, ST77XX_RED, ST77XX_GREEN, ST77XX_BLUE
ST77XX_CYAN, ST77XX_MAGENTA, ST77XX_YELLOW

// Custom colors (constantes.h:206-215)
GRAY_COLOR   = 0x7BEF    ICE_WHITE    = 0xFFFD
LIGHT_BLUE   = 0x03EF    LIGHT_RED    = 0xFBE8
CYAN_COLOR   = 0x07FF    ORANGE_COLOR = 0xFD60
PURPLE_COLOR = 0xF81F    YELLOW_COLOR = 0xFFE0
BEIGE_COLOR  = 0xF7BB
OLIVE_GREEN  = 0x5AA5
```

### Key Display Functions

```c
// Display preset name/number
void imprimirLetra(const char* text, uint16_t color)
void showOnDisplay(int preset)

// Display bank selection
void print_bank_color(char* a, char* b, char* c, int colorA, int colorB, int colorC)

// Tap tempo BPM display
void updateDisplay_Tap(unsigned int bpm)

// Effect editor screen
void screenEFX_edit(char* blockName, int ccNumber)
```

---

## LED System

### Hardware
- **8× WS2812B RGB LEDs** (NeoPixel)
- **Pin**: GPIO14
- **Brightness**: Configurable 0-255 (stored in EEPROM address 1009)

### Color Mapping

```c
cores[0]  = Red (255,0,0)        // Bank A
cores[1]  = Green (0,255,0)      // Bank B
cores[2]  = Blue (0,0,255)       // Bank C
cores[3]  = Yellow (255,255,0)
cores[4]  = Magenta (255,0,255)
cores[5]  = Cyan (0,255,255)
cores[6]  = Orange (255,165,0)
cores[7]  = White (255,255,255)
cores[8]  = Off (0,0,0)
cores[9]  = Light Red
cores[10] = Wine (128,0,0)
cores[11] = Purple (128,0,128)
```

### Key LED Functions

```c
void setPixelColor(int led, uint32_t color)  // Set single LED
void apagaLed()                              // Turn off all LEDs
void blinkRed()                              // Startup blink pattern
void ledRedOn(int led, uint8_t brightness)   // Set LED to red
void ledGreenOn(int led, uint8_t brightness) // Set LED to green
void ledBlueOn(int led, uint8_t brightness)  // Set LED to blue
```

### LED Feedback Patterns
- **Boot**: Red flash on all LEDs
- **Bank A active**: LED lights red
- **Bank B active**: LED lights green
- **Bank C active**: LED lights blue
- **Preset assigned**: Blue flash (2s hold confirmation)
- **Tap tempo**: LED 7 blinks at BPM rate

---

## WiFi & OTA Update System

### Entering Update Mode

**Method 1**: Hold Button 6 during power-on
**Method 2**: Menu → Update → Hold Button 6 (2s)

This sets `EEPROM[515] = 0` and reboots into WiFi config mode.

### WiFi Manager Flow

1. ESP32 creates AP: **"W&R-MIDI-UPDATE"**
2. Password: **"password"**
3. Connect and navigate to: **192.168.4.1**
4. Configure WiFi credentials
5. Upload firmware via web interface
6. Hold Button 5 during next boot to return to normal mode

### Update Flag Management

```c
UPDATE_FLAG_ADDR = 515  // EEPROM address

// Set mode
updateEeprom(UPDATE_FLAG_ADDR, 0);  // Enable update mode
updateEeprom(UPDATE_FLAG_ADDR, 1);  // Enable normal mode
ESP.restart();
```

**⚠️ Important**: After OTA update, you must manually reset the flag by holding Button 5 during boot, or the device will stay in update mode.

---

## Development Workflows

### Building & Uploading

**Requirements**:
- Arduino IDE 2.x or PlatformIO
- ESP32 board support (Espressif)
- Board: "ESP32S3 Dev Module" or "Waveshare ESP32-S3-Zero"

**Required Libraries**:
```cpp
Adafruit_NeoPixel
Adafruit_GFX
Adafruit_ST7789
WiFiManager (tzapu)
EEPROM (built-in)
```

**Upload Settings**:
- USB CDC On Boot: Enabled
- Flash Size: 4MB
- Upload Speed: 921600

### Adding a New Preset Bank

To add a 4th bank (e.g., Bank D):

1. **Update constantes.h**:
```c
// Add bank D arrays
const char *myStrings[4][8] = {
  { "A-1", ... "A-8" },
  { "B-1", ... "B-8" },
  { "C-1", ... "C-8" },
  { "D-1", ... "D-8" }  // NEW
};

unsigned int preset_AmperoD[] = { 348, 349, 350, 351, 352, 353, 354, 355 };
int store_bank_MSB_D[] = { 374, 375, 376, 377, 378, 379, 380, 381 };
```

2. **Create bancoD_AM() in bancos.ino**:
```c
void bancoD_AM() {
  // Copy structure from bancoA_AM(), change indices to [3]
}
```

3. **Update loop() in main .ino**:
```c
} else if (counter1 == 3) {
  bancoD_AM();
  efx_in();
  checkForModeChange();
  editAmpero();
  menu_global_init();
}
```

4. **Update up_down_bank()** in bancos.ino to cycle 0-3

### Adding a New MIDI Device Profile

To support a new multi-effects unit:

1. **Define CC mappings in constantes.h**:
```c
// Example for new device "FX-9000"
char *blocosEfx_FX9000[] = { "COMP", "DIST", "MOD", "DELAY", "REVERB" };
int ccEfx_FX9000[] = { 20, 21, 22, 23, 24 };
```

2. **Add device selection menu** (in menu.ino):
```c
void select_device() {
  // Use buttons to choose device profile
  // Copy chosen array to active ccEfx_AS2[]
}
```

3. **Store device ID in EEPROM** (choose unused address like 1008)

### Debugging Tips

**Enable Serial Debugging**:
```c
Serial.begin(115200);  // Already in setup()
Serial.println("Debug message");
```

**EEPROM Inspection**:
```c
void dump_eeprom(int start, int count) {
  for (int i = start; i < start + count; i++) {
    Serial.printf("EEPROM[%d] = %d\n", i, EEPROM.read(i));
  }
}
```

**Button State Monitoring**:
```c
// In loop(), temporarily add:
if (foot_1) Serial.printf("Btn1: %d\n", foot_1);
```

**Common Issues**:
- **Display not updating**: Check SPI speed (24MHz), verify pins
- **MIDI not sending**: Verify baud rate (31250), check TX wiring
- **LEDs flickering**: Check power supply (5V/2A minimum)
- **Buttons unresponsive**: Verify INPUT_PULLUP mode, check debounce timing
- **WiFi won't start**: Ensure `UPDATE_FLAG_ADDR` is set to 0

---

## Code Conventions

### Naming Conventions

**Variables**:
- **Global state**: `Modo`, `Preset`, `Bank`, `counter`
- **EEPROM addresses**: `store_*`, `EEPROM_*_ADDRESS`
- **MIDI values**: lowercase + underscore: `midi_channel`, `msb`, `currentPC`
- **UI elements**: `foot_1` through `foot_10`, `menu`, `efx`

**Functions**:
- **Mode handlers**: `modo*()`, `checkForModeChange()`
- **Bank operations**: `banco[A|B|C]_AM()`
- **MIDI commands**: `midi*()` prefix
- **Display**: camelCase like `imprimirLetra()`, `showOnDisplay()`
- **LEDs**: camelCase like `setPixelColor()`, `apagaLed()`
- **EEPROM**: `updateEeprom()`, `clear_memo()`

### Code Style

**Indentation**: 2 spaces (Arduino standard)

**Braces**: K&R style
```c
if (condition) {
  statement;
} else {
  statement;
}
```

**Comments**:
- Use `//` for single-line comments
- Use `/* */` for multi-line or disabling code blocks
- Portuguese mixed with English (original developer preference)

### Multi-file Compilation Order

⚠️ **Critical**: Arduino concatenates .ino files alphabetically. This means:

1. **Forward declarations required** if function is called before its file
2. **Global variables in constantes.h** are accessible everywhere after inclusion
3. **Functions in bancos.ino can call functions in menu.ino** (m > b alphabetically)

**Best Practice**: Declare function prototypes in main .ino if ordering issues occur:
```c
// Add to main .ino before setup()
void bancoA_AM();
void imprimirLetra(const char*, uint16_t);
void midiProgChange(uint8_t);
```

---

## Important Notes for AI Assistants

### DO:
✅ **Read existing code carefully** before making changes - this is a working hardware project
✅ **Test EEPROM changes thoroughly** - corruption will brick user settings
✅ **Preserve button timing constants** - hardware debouncing is calibrated
✅ **Maintain MIDI channel consistency** - hard-coded to channel 1 in multiple places
✅ **Respect display coordinate system** - rotation affects x/y orientation
✅ **Keep LED brightness configurable** - users have different visibility needs
✅ **Update BOTH the preset array AND EEPROM addresses** when modifying banks
✅ **Comment out unused code** rather than deleting (preserves device profiles)
✅ **Use `updateEeprom()` wrapper** - includes commit() and duplicate write protection

### DON'T:
❌ **Don't change EEPROM addresses** without migrating existing data
❌ **Don't modify button debounce logic** without hardware testing
❌ **Don't assume USB MIDI works** - it's commented out, use UART only
❌ **Don't change SPI speed** (24MHz) - display timing is sensitive
❌ **Don't remove WiFiManager timeout** - prevents boot lockup
❌ **Don't add delays in loop()** - breaks button responsiveness
❌ **Don't use Serial.print in production** - MIDI UART shares pins
❌ **Don't enable Bluetooth** without testing - NimBLE code is incomplete

### Testing Checklist for Changes:

Before committing changes, verify:
- [ ] All 8 buttons respond correctly (short + long press)
- [ ] Display shows correct preset/bank names
- [ ] LEDs illuminate in correct colors
- [ ] MIDI messages send (use MIDI monitor tool)
- [ ] EEPROM saves/loads settings after reboot
- [ ] WiFi update mode accessible (hold Btn6 at boot)
- [ ] No new compiler warnings
- [ ] Code compiles for ESP32-S3 target

### Common Modification Requests:

**"Add support for 128 presets per bank"**:
- Already supported via MSB switching (Button 3 in preset mode)
- Each bank can address 128 presets by cycling MSB 0-2 → 3×128 = 384 total

**"Change MIDI channel"**:
- Currently hard-coded. To make dynamic:
  1. Remove hard-coded `midi_channel = 1` in `midiProgChange()`/`midiCtrlChange()`
  2. Add menu item to set `midiCh` variable
  3. Save to EEPROM address 1

**"Add expression pedal"**:
- Use GPIO45 or GPIO42 (currently Btn9/Btn10)
- Change pinMode to INPUT (analog read)
- Use `analogRead()` and map 0-4095 → 0-127
- Send CC via `midiCtrlChange(expressionCC, value)`

**"Support USB MIDI"**:
- Uncomment lines 11-13 in main .ino
- Enable TinyUSB or ESP32-USB-MIDI library
- Duplicate MIDI send calls for both UART and USB

---

## State Machine Overview

Understanding the controller's state flow is critical for modifications:

```
BOOT
  ├─→ [Btn6 held] → UPDATE_MODE (WiFi config)
  │                      ↓
  │                  WiFi setup → OTA upload → [Btn5 held on reboot]
  │                                                      ↓
  └─→ NORMAL_MODE → Load EEPROM[1001] (Modo)
                           ├─→ MODO_BANCO (0)
                           │      ├─→ Bank A/B/C selection
                           │      ├─→ Preset 1-8 in bank
                           │      ├─→ [Btn hold] → Assign preset
                           │      └─→ [Btn1 hold 2s] → MODO_MENU
                           │
                           ├─→ MODO_PRESET (1)
                           │      ├─→ Scroll presets 0-127
                           │      ├─→ Cycle MSB 0-2
                           │      └─→ [Btn1 hold 2s] → MODO_MENU
                           │
                           ├─→ MODO_TANK_G (2)
                           │      ├─→ BLE connect to Tank-G
                           │      ├─→ P1-A → P9-D navigation
                           │      └─→ [Btn4 hold] → Toggle BLE
                           │
                           ├─→ MODO_EFX (3)
                           │      ├─→ Toggle effects 1-8
                           │      └─→ [Btn1 hold 2s] → MODO_MENU
                           │
                           └─→ MODO_MENU (4)
                                  ├─→ [0] Edit Programs
                                  ├─→ [1] Save Effects
                                  ├─→ [2] Update (→ WiFi mode)
                                  ├─→ [3] Reset Global (EEPROM clear)
                                  └─→ [4] Exit → Return to previous Modo
```

**Mode Switching**: Long press Btn1 (2s) from most modes to enter MODO_MENU.

---

## Version History & Target Devices

This codebase has evolved through several device targets:

1. **Original**: Ampero Mini (CCs 48-57, 10 effects)
2. **Ampero AS2**: 12 effects (CCs 48-59) - commented out in constantes.h
3. **Current: HX Stomp**: 8 effects (CCs 90-97) - active configuration
4. **Tank-G**: Via Bluetooth (P1-A through P9-D format)

When modifying, check for commented-out sections marked with device names.

---

## Contact & Support

This is a **custom hardware project**. For questions:
- Check commented code - many features are disabled, not deleted
- Test on actual hardware - button timing is critical
- Use MIDI monitor tools to debug communication issues
- Serial console (115200 baud) shows boot and state information

**WiFi AP for updates**: "W&R-MIDI-UPDATE" / "password" / 192.168.4.1

---

*This documentation was generated by analyzing the codebase. For the most accurate information on uncommented features, refer to the source code directly.*
