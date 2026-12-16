# WiFi Provisioning Setup Instructions

## Required Libraries

Install these libraries via Arduino Library Manager (Sketch → Include Library → Manage Libraries):

1. **WiFiManager by tzapu** (v2.0.16-rc.2 or later)
   - Search for "WiFiManager" and install the one by tzapu
   - This handles the captive portal and WiFi configuration

2. **QRCode by Richard Moore** (v0.0.1 or later)
   - Search for "QRCode" and select the one by Richard Moore
   - This generates QR codes that we'll display on the e-ink screen

## Hardware Connections

Make sure your ESP32 is connected to the e-ink display as follows:
- Pin A14 (GPIO34) → BUSY
- Pin A15 (GPIO35) → RES (Reset)
- Pin A16 (GPIO36) → DC (Data/Command)
- Pin A17 (GPIO37) → CS (Chip Select)
- Pin 18 → SCL (SPI Clock)
- Pin 23 → SDA (SPI Data)

## How It Works

1. **First Boot**: 
   - ESP32 creates a WiFi access point named "Nook-XXXXXX"
   - QR code is displayed on the e-ink screen
   - Scan QR code with your phone's camera app

2. **Configuration**:
   - Your phone will connect to the ESP32's WiFi network
   - A captive portal opens automatically (or go to 192.168.4.1)
   - Select your home WiFi network and enter the password
   - ESP32 saves credentials and connects

3. **Subsequent Boots**:
   - ESP32 automatically connects to your saved WiFi
   - Display shows "Connected" status with IP address

## QR Code Format

The QR code uses the WiFi configuration format:
```
WIFI:T:nopass;S:Nook-XXXXXX;P:;;
```

Modern phones (iOS 11+, Android 10+) can scan this with the camera app and automatically connect.

## Troubleshooting

- **Display not updating**: Check SPI connections and power supply
- **Can't scan QR code**: Ensure good lighting and camera focus
- **WiFi doesn't connect**: Try resetting WiFi credentials by holding a button (we can add this feature)
- **Timeout occurs**: The config portal stays open for 5 minutes, then restarts

## Customization Options

You can modify these in the code:
- AP name prefix: Change `"Nook-"` to your preferred name
- Timeout duration: Change `setConfigPortalTimeout(300)` (seconds)
- QR code size and position: Adjust `scale` and `qrX`, `qrY` values
- Display messages: Customize text in display functions
