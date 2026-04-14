# HomeKitStatusToggle

An ESP32 program that exposes a simple on/off toggle to HomeKit. Useful as a
persistent boolean flag you can set from the Home app or Siri and use as a
condition in HomeKit automations.

## Hardware

- Any ESP32 dev board (tested on ESP32-WROOM-32)
- USB cable for initial flash; subsequent updates via OTA

## Setup

### 1. Install toolchain

Install [PlatformIO](https://platformio.org/install/cli) (VS Code extension or CLI):

```bash
brew install platformio   # or use the VS Code PlatformIO extension
```

### 2. Flash the firmware

```bash
cd HomeKitStatusToggle
pio run --target upload
pio device monitor        # watch serial output
```

### 3. Connect to WiFi

On first boot the ESP32 has no WiFi credentials. HomeSpan will start a setup
access point named **HomeSpan-Setup**:

1. Connect your phone/computer to `HomeSpan-Setup`
2. A captive portal opens — enter your WiFi SSID and password
3. The ESP32 reboots and connects to your network

### 4. Pair with HomeKit

1. Open the **Home** app → tap **+** → **Add Accessory**
2. Tap **More options** (the accessory won't appear via auto-discovery until
   paired)
3. Enter the pairing code: **466-37-726**
4. The "Status Toggle" switch appears in your Home

### 5. Use in automations

The switch state persists across reboots. Use it as a condition in any
HomeKit automation:

- **Trigger**: some event (time, sensor, another device)
- **Condition**: "Status Toggle is On"
- **Action**: whatever you want to gate

## Configuration

| Constant | File | Default | Notes |
|---|---|---|---|
| `SETUP_CODE` | `src/main.cpp` | `46637726` | HomeKit pairing PIN |
| `DEVICE_NAME` | `src/main.cpp` | `Status Toggle` | Name shown in Home app |
| Status LED pin | `src/main.cpp` | GPIO 2 | Onboard LED on most boards |
| Control button pin | `src/main.cpp` | GPIO 0 | BOOT button |

## Control button behavior

| Action | Effect |
|---|---|
| Hold 3 s | Enter HomeKit pairing mode |
| Hold 10 s | Factory reset (clears WiFi + HomeKit pairing) |

## OTA updates

After the first USB flash, subsequent firmware updates can be pushed over WiFi:

```bash
pio run --target upload --upload-port <ESP32_IP_ADDRESS>
```

Find the IP in the serial monitor output on boot.
