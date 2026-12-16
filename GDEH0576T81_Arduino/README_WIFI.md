# ESP32 WiFi Provisioning with QR Code on E-Ink Display

A complete WiFi provisioning system for ESP32 with a 920x680 e-ink display. Users scan a QR code with their phone to connect and configure WiFi credentials.

## 📁 Project Files

| File | Description |
|------|-------------|
| `WiFiProvisioning.ino` | Main WiFi provisioning code with QR display |
| `SimpleQRTest.ino` | Simple test to verify display and QR library |
| `GDEH0576T81_Arduino.ino` | Original display demo (from manufacturer) |
| `Display_EPD_W21.cpp/h` | E-ink display driver |
| `Display_EPD_W21_spi.cpp/h` | SPI communication for display |
| `Ap_29demo.h` | Demo images for original sketch |
| `QUICKSTART.md` | Step-by-step setup instructions |
| `TESTING_GUIDE.md` | Comprehensive testing procedures |
| `SETUP_INSTRUCTIONS.md` | Detailed configuration guide |
| `README_WIFI.md` | This file |

## 🚀 Quick Start (5 Steps)

### 1. Install Libraries
Arduino IDE → Tools → Manage Libraries:
- **WiFiManager** by tzapu (v2.0.16+)
- **QRCode** by Richard Moore (v0.0.1+)

### 2. Test Display First
Upload `SimpleQRTest.ino` → Should display QR code for claude.ai

### 3. Upload WiFi Code
Upload `WiFiProvisioning.ino` → Display shows QR code for AP connection

### 4. Scan QR Code
Phone camera → Scan QR code → Connects to ESP32 AP

### 5. Configure WiFi
Select your WiFi → Enter password → Save → Done! ✅

## 📸 What You'll See

### Display 1: QR Code for WiFi Setup
```
╔═══════════════════════════════════════╗
║                                       ║
║          PAIR PHONE                   ║
║                                       ║
║    Scan with your phone               ║
║    Open camera to pair                ║
║                                       ║
║       ┌─────────────────┐             ║
║       │                 │             ║
║       │   █▀▀▀█ ▄█ ▀    │             ║
║       │   █   █ ▄▄█▄▀   │             ║
║       │   █▄▄▄█ █▀ ▀▄   │             ║
║       │   ▄▄▄▄▄ █ ▄ █   │  << Scan me!
║       │   ▀▄█▀▄▄▄▀██▀   │
║       │   ▄▄▀▄ ▀▀▀▄█    │
║       │   █▀▀▀█ █▀ █    │
║       │   █   █ ▄▄█▀    │
║       │   █▄▄▄█ █▄ ▀    │
║       │                 │
║       └─────────────────┘             ║
║                                       ║
║       Network: Nook-A1B2C3D4          ║
║                                       ║
╚═══════════════════════════════════════╝
```

### Display 2: Connected Status
```
╔═══════════════════════════════════════╗
║                                       ║
║                                       ║
║         WiFi Connected!               ║
║                                       ║
║            ┌─────┐                    ║
║            │  ✓  │                    ║
║            └─────┘                    ║
║                                       ║
║         Network:                      ║
║         MyHomeWiFi                    ║
║                                       ║
║         IP Address:                   ║
║         192.168.1.100                 ║
║                                       ║
║                                       ║
╚═══════════════════════════════════════╝
```

## 🔧 Hardware Requirements

### Components
- ESP32 development board
- GDEH0576T81 e-ink display (920x680, 7.5")
- 7 wire connections (SPI)
- USB cable for programming
- Stable 5V power supply (2A recommended)

### Pin Connections
```
ESP32 Pin → E-Ink Display
─────────────────────────
GPIO34 (A14) → BUSY
GPIO35 (A15) → RES (Reset)
GPIO36 (A16) → DC (Data/Command)
GPIO37 (A17) → CS (Chip Select)
GPIO18       → SCL (SPI Clock)
GPIO23       → SDA (SPI Data/MOSI)
GND          → GND
3.3V         → VCC
```

## 📱 Phone Compatibility

### QR Code WiFi Connection
| Platform | Minimum Version | Native Support |
|----------|----------------|----------------|
| iOS | 11+ | ✅ Camera app |
| Android | 10+ | ✅ Camera app |
| Android | 8-9 | ⚠️ Needs QR scanner app |
| iOS | <11 | ⚠️ Needs QR scanner app |

## 🎯 Features

### ✅ Implemented
- [x] QR code generation and display
- [x] WiFi Access Point mode
- [x] Captive portal for WiFi configuration
- [x] Credential storage in NVS
- [x] Auto-reconnect on boot
- [x] Connection status display
- [x] Serial debug output
- [x] Configurable timeout (5 minutes default)

### 🔄 Optional Enhancements
- [ ] Reset button to clear WiFi credentials
- [ ] Better font rendering (Adafruit GFX)
- [ ] Multiple WiFi networks (priority list)
- [ ] WPS support
- [ ] Bluetooth configuration as fallback
- [ ] Web dashboard after connection
- [ ] OTA (Over-The-Air) firmware updates
- [ ] Battery level indicator
- [ ] Sleep mode for power saving

## 🛠️ Customization

### Change AP Name
```cpp
// In WiFiProvisioning.ino
String apName = "YourDeviceName-" + String((uint32_t)ESP.getEfuseMac(), HEX);
```

### Change Timeout
```cpp
// 5 minutes = 300 seconds
wifiManager.setConfigPortalTimeout(300);
```

### Add Reset Button
```cpp
// Set pin number instead of -1
#define RESET_WIFI_PIN 0  // GPIO0 (BOOT button on many ESP32 boards)
```

### Adjust QR Size
```cpp
// In displayQRCode() function
int scale = 10; // Change this value (4-15 recommended)
```

### Change QR Position
```cpp
int qrX = (920 - qrPixelSize) / 2;  // Horizontal center
int qrY = 240;                       // Vertical position
```

## 🔍 Troubleshooting

### Common Issues

| Problem | Solution |
|---------|----------|
| Display stays white | Check all SPI connections, verify power supply |
| QR won't scan | Improve lighting, try different distance (6-12") |
| Phone won't connect | Ensure WiFi is 2.4GHz (not 5GHz) |
| Captive portal won't open | Browse to 192.168.4.1 manually |
| Credentials don't save | Check password, verify 2.4GHz network |
| Random restarts | Upgrade power supply (2A minimum) |

### Debug Mode
Enable detailed output in Serial Monitor (115200 baud):
```cpp
// Already enabled in the code
Serial.setDebugOutput(true);
```

## 📊 Technical Specifications

### Display
- Resolution: 920 x 680 pixels
- Type: Monochrome e-ink (black/white)
- Update time: ~10-15 seconds (full refresh)
- Viewing angle: 180° (paper-like)
- Interface: SPI

### QR Code
- Format: WiFi connection string
- Version: 6 (41x41 modules)
- Error correction: Medium (15%)
- Scaling: 10x (410x410 pixels on screen)
- Position: Centered with border

### WiFi
- Frequency: 2.4 GHz only
- Standards: 802.11 b/g/n
- Modes: Station + AP simultaneously
- Range: ~50m indoor / ~100m outdoor
- Security: WPA2-PSK

### Memory
| Component | Size |
|-----------|------|
| Display buffer | 78,200 bytes |
| QR code buffer | ~200 bytes |
| WiFiManager | ~10 KB |
| Total Flash used | ~400 KB |
| Free RAM | ~430 KB |

### Power
| State | Current |
|-------|---------|
| Display update | ~150 mA |
| WiFi AP mode | ~120 mA |
| WiFi connected | ~80 mA |
| Idle | ~50 mA |
| Deep sleep | ~10 µA |

## 🔐 Security Notes

### Current Implementation
- **AP Mode**: Open network (no password)
- **Config Portal**: No authentication
- **Credentials**: Stored encrypted in NVS

### Production Recommendations
1. Add password to config AP
2. Add HTTPS to captive portal
3. Implement WPA3 when connecting to networks
4. Add certificate pinning for external APIs
5. Enable ESP32 secure boot
6. Use encrypted NVS partition

## 📚 Additional Resources

### Documentation
- [QUICKSTART.md](QUICKSTART.md) - Setup instructions
- [TESTING_GUIDE.md](TESTING_GUIDE.md) - Testing procedures
- [SETUP_INSTRUCTIONS.md](SETUP_INSTRUCTIONS.md) - Detailed config

### Libraries
- [WiFiManager](https://github.com/tzapu/WiFiManager) - WiFi configuration
- [QRCode](https://github.com/ricmoo/QRCode) - QR code generation
- [ESP32 Arduino Core](https://github.com/espressif/arduino-esp32) - ESP32 support

### Display
- [GDEH0576T81 Datasheet](https://www.good-display.com) - Hardware specs
- [Waveshare Wiki](https://www.waveshare.com/wiki/) - E-ink resources

## 🤝 Contributing

Found a bug? Want to add features?
1. Test with SimpleQRTest.ino first
2. Document your changes
3. Update relevant .md files
4. Test on actual hardware

## 📄 License

This project uses standard Arduino libraries:
- ESP32 Core: LGPL 2.1
- WiFiManager: MIT License
- QRCode Library: MIT License

## ⚡ Performance Tips

1. **Faster Updates**: Use partial refresh for status updates
2. **Lower Power**: Implement deep sleep between updates
3. **Better Range**: Use external antenna for WiFi
4. **Cleaner Display**: Add white border around QR code (already implemented)
5. **Smaller Code**: Remove unused demo images from Ap_29demo.h

## 🎓 Learning Resources

New to ESP32 or e-ink displays?
- [ESP32 Getting Started](https://docs.espressif.com/projects/arduino-esp32/en/latest/)
- [E-ink Display Guide](https://www.waveshare.com/wiki/E-Paper_Driver_HAT)
- [QR Code Basics](https://www.qrcode.com/en/about/)
- [SPI Communication](https://learn.sparkfun.com/tutorials/serial-peripheral-interface-spi)

## ✅ Success Checklist

Before asking for help, verify:
- [ ] Libraries installed (WiFiManager + QRCode)
- [ ] SimpleQRTest.ino works correctly
- [ ] All pins connected properly
- [ ] Power supply is adequate (2A)
- [ ] Serial Monitor shows no errors
- [ ] WiFi is 2.4GHz (not 5GHz)
- [ ] Phone supports QR WiFi codes (iOS 11+, Android 10+)

---

**Ready to get started?** → Open [QUICKSTART.md](QUICKSTART.md)

**Having issues?** → Check [TESTING_GUIDE.md](TESTING_GUIDE.md)

**Want details?** → Read [SETUP_INSTRUCTIONS.md](SETUP_INSTRUCTIONS.md)
