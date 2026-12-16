# Quick Start Guide - WiFi Provisioning with QR Code

## Step 1: Install Required Libraries

Open Arduino IDE and install these libraries via **Tools → Manage Libraries**:

### 1. WiFiManager
- Search for: `WiFiManager`
- Author: **tzapu**
- Version: 2.0.16-rc.2 or later
- Click **Install**

### 2. QRCode
- Search for: `QRCode`  
- Author: **Richard Moore**
- Version: 0.0.1 or later
- Click **Install**

## Step 2: Upload the Code

1. Open `WiFiProvisioning.ino` in Arduino IDE
2. Select your ESP32 board: **Tools → Board → ESP32 Dev Module**
3. Select the correct COM port: **Tools → Port → (your port)**
4. Click **Upload** ⬆️

## Step 3: First Run

1. After upload, open **Serial Monitor** (Tools → Serial Monitor)
2. Set baud rate to **115200**
3. Watch the serial output - it will show:
   ```
   === ESP32 WiFi Provisioning with E-Ink Display ===
   Starting WiFi configuration mode...
   Starting Access Point: Nook-XXXXXXXX
   ```

4. The e-ink display will show:
   - Title: "PAIR PHONE"
   - A QR code in the center
   - Text: "Scan to connect to WiFi"
   - Footer: Your AP name (Nook-XXXXXXXX)

## Step 4: Connect Your Phone

### Option A: Scan QR Code (Easiest)
1. Open your phone's **Camera app**
2. Point it at the QR code on the display
3. Tap the notification that appears
4. Your phone connects to the ESP32's WiFi automatically

### Option B: Manual Connection
1. Open WiFi settings on your phone
2. Connect to network: **Nook-XXXXXXXX**
3. A captive portal should open automatically
4. If not, navigate to: **http://192.168.4.1**

## Step 5: Configure WiFi

1. The configuration portal will show your available WiFi networks
2. Select your home WiFi network
3. Enter your WiFi password
4. Click **Save**

5. The ESP32 will:
   - Save your credentials
   - Restart
   - Connect to your WiFi
   - Show "WiFi Connected!" on the display with your IP address

## Troubleshooting

### Display shows nothing
- Check all SPI connections (BUSY, RES, DC, CS, SCL, SDA)
- Verify power supply is adequate (ESP32 + e-ink needs good power)
- Check serial monitor for initialization errors

### Can't scan QR code
- Ensure good lighting
- Try different distances (QR codes work best 6-12 inches away)
- If QR doesn't work, use manual connection (Option B above)

### WiFi doesn't save
- Check serial monitor for errors
- Try connecting closer to your WiFi router
- Ensure password is correct (case-sensitive!)

### Want to reset WiFi credentials
1. Add a reset button to ESP32 (see advanced options below)
2. Or, upload the code with `wifiManager.resetSettings();` added to `setup()`
3. Remove the line and re-upload after reset

## Next Steps

### Add a Reset Button (Optional)
1. Connect a button between any GPIO pin and GND
2. Add a pull-up resistor (10kΩ) to 3.3V
3. Edit the code: Change `#define RESET_WIFI_PIN -1` to your pin number (e.g., `#define RESET_WIFI_PIN 0`)
4. Hold button during boot to clear WiFi credentials

### Customize the Display
The basic text functions are placeholders. For better fonts:
- Install **Adafruit GFX** library
- Install **Fonts** for various sizes
- Modify the `drawTextLarge()` and `drawTextSmall()` functions

### Add Your Application Code
Add your main application logic in the `loop()` function:
```cpp
void loop() {
  // Keep WiFi alive
  if (WiFi.status() != WL_CONNECTED) {
    startConfigPortal();
  }

  // YOUR CODE HERE
  // - Read sensors
  // - Update display
  // - Make HTTP requests
  // etc.

  delay(1000);
}
```

## How It Works

1. **QR Code Format**: Uses standard WiFi format `WIFI:T:nopass;S:SSID;P:;;`
2. **Captive Portal**: WiFiManager creates a web server at 192.168.4.1
3. **Credentials Storage**: Saved in ESP32's NVS (non-volatile storage)
4. **Auto-Reconnect**: On next boot, connects automatically

## Specifications

- **Display**: 920x680 pixels, monochrome e-ink
- **QR Code**: Version 6 (41x41 modules), scaled ~10x for visibility
- **WiFi**: 2.4GHz (ESP32 doesn't support 5GHz)
- **Config Timeout**: 5 minutes (300 seconds)
- **Memory**: ~78KB for display buffer

## Support

If you encounter issues:
1. Check serial monitor output
2. Verify all hardware connections
3. Ensure libraries are installed correctly
4. Try uploading a simple WiFi example first to verify ESP32 WiFi works
