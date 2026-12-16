# Testing Guide - Step by Step

## Phase 1: Test Your Display (5 minutes)

### Upload the Simple Test
1. Open `SimpleQRTest.ino` in Arduino IDE
2. Upload to your ESP32
3. Open Serial Monitor (115200 baud)

### Expected Serial Output:
```
=== Simple QR Code Test ===
Initializing display...
Generating QR code...
Creating QR code for: https://claude.ai
QR code size: 29 modules
QR pixel size: 290x290
Drawing QR code...
Updating e-ink display...
Done! Scan the QR code with your phone's camera.
```

### Expected Display:
- White background
- Black QR code centered on screen
- Black border around QR code
- QR code should be ~290x290 pixels (about 3 inches square)

### Test the QR Code:
1. Open your phone's camera app
2. Point at the display
3. Should show notification: "Open claude.ai"
4. ✅ **If this works, your display and QR library are working!**

### If Display Doesn't Update:
- Check all pin connections
- Verify display power (needs 3.3V + stable current)
- Look for errors in Serial Monitor
- Try the original `GDEH0576T81_Arduino.ino` demo first

---

## Phase 2: Test WiFi Provisioning (10 minutes)

### Upload WiFi Code
1. Open `WiFiProvisioning.ino` in Arduino IDE
2. Upload to your ESP32
3. Open Serial Monitor (115200 baud)

### Expected Serial Output:
```
=== ESP32 WiFi Provisioning with E-Ink Display ===
Starting WiFi configuration mode...
Starting Access Point: Nook-A1B2C3D4
Generating QR code...
Text: WIFI:T:nopass;S:Nook-A1B2C3D4;P:;;
QR code size: 41 modules
```

### Expected Display:
```
┌─────────────────────────────────┐
│                                 │
│         PAIR PHONE              │
│                                 │
│   Scan with your phone          │
│   Open camera to pair           │
│                                 │
│    ┌─────────────────┐          │
│    │  ███ ▄▄▄▄▄ ███  │          │
│    │  ███ █   █ ███  │          │
│    │  ███ █▄▄▄█ ███  │          │
│    │  ▄▄▄ ▄ ▄ ▄ ▄▄▄  │          │
│    │  ████ QR  ████  │  <-- QR Code
│    │  ▄▄▄ ▄▄▄▄▄ ▄▄▄  │
│    │  ███ █   █ ███  │
│    │  ███ █▄▄▄█ ███  │
│    │  ███ ▄▄▄▄▄ ███  │
│    └─────────────────┘          │
│                                 │
│      Network: Nook-A1B2C3D4     │
│                                 │
└─────────────────────────────────┘
```

### Connect Your Phone

#### Method 1: Scan QR Code (iOS 11+, Android 10+)
1. Open Camera app
2. Point at QR code
3. Should show: "Join Network 'Nook-XXXXXX'"
4. Tap notification
5. Phone connects automatically
6. Browser opens to 192.168.4.1
7. ✅ **This is the easiest method!**

#### Method 2: Manual Connection
1. Open WiFi settings
2. Select: `Nook-XXXXXX`
3. Wait for captive portal (or browse to 192.168.4.1)

### Configure Your WiFi
1. Portal shows available networks
2. Click your WiFi network name
3. Enter password
4. Click **Save**

### Expected After Save:
Serial Monitor:
```
WiFi configuration saved!
Connected to WiFi!
IP Address: 192.168.1.XXX
```

Display:
```
┌─────────────────────────────────┐
│                                 │
│      WiFi Connected!            │
│                                 │
│         ┌─────┐                 │
│         │  ✓  │  <-- Check box  │
│         └─────┘                 │
│                                 │
│      Network:                   │
│      YourWiFiName               │
│                                 │
│      IP Address:                │
│      192.168.1.123              │
│                                 │
└─────────────────────────────────┘
```

---

## Phase 3: Test Reconnection

### Power Cycle Test
1. Unplug ESP32
2. Wait 5 seconds
3. Plug back in
4. Watch Serial Monitor

Expected:
```
=== ESP32 WiFi Provisioning with E-Ink Display ===
Already connected to: YourWiFiName
IP Address: 192.168.1.123
```

✅ **Should reconnect automatically without showing QR code!**

---

## Troubleshooting

### Issue: QR Code Doesn't Scan

**Symptoms:**
- Phone camera doesn't recognize QR code
- No notification appears

**Solutions:**
1. **Lighting**: Ensure good, even lighting (QR codes need contrast)
2. **Distance**: Try 6-12 inches away from display
3. **Angle**: Point camera straight at display (not at angle)
4. **Phone Support**: 
   - iOS: Requires iOS 11+ 
   - Android: Requires Android 10+ or QR scanner app
5. **QR Size**: If too small/large, adjust `scale` in code
6. **Alternative**: Use manual WiFi connection method

### Issue: Can't Connect to Access Point

**Symptoms:**
- Phone says "Can't connect to network"
- Password prompt appears (shouldn't happen)

**Solutions:**
1. Check Serial Monitor - is AP started?
2. Try forgetting the network on phone and reconnecting
3. Restart ESP32
4. Check ESP32 antenna (if using external antenna)

### Issue: Captive Portal Doesn't Open

**Symptoms:**
- Connected to WiFi but no webpage opens
- Can't access 192.168.4.1

**Solutions:**
1. **Manual navigation**: Open browser, go to `http://192.168.4.1`
2. **Disable mobile data**: Turn off cellular data temporarily
3. **iOS**: Go to Settings > WiFi > (i) next to Nook network > Auto-Login
4. **Android**: Check notification area for "Sign in to network"

### Issue: WiFi Credentials Don't Save

**Symptoms:**
- After entering password, ESP32 doesn't connect
- Keeps showing QR code on restart

**Solutions:**
1. Check password (case-sensitive!)
2. Ensure WiFi is 2.4GHz (ESP32 doesn't support 5GHz)
3. Try closer to router during setup
4. Check Serial Monitor for error messages
5. Verify NVS partition isn't corrupted (re-flash ESP32)

### Issue: Display Stays White/Blank

**Symptoms:**
- Display doesn't show QR code
- Only white screen

**Solutions:**
1. Check all SPI connections (see hardware section)
2. Verify BUSY pin is working (should toggle during updates)
3. Test with original demo: `GDEH0576T81_Arduino.ino`
4. Check display power supply (needs clean 3.3V)
5. Add delay after `EPD_init()` (some displays need more time)

---

## Performance Notes

### Timing
- **QR Code Generation**: ~200ms
- **Display Update**: ~10-15 seconds (e-ink is slow!)
- **WiFi Connection**: 2-5 seconds
- **Total Setup Time**: ~30 seconds first boot

### Memory Usage
- **Display Buffer**: 78,200 bytes (76 KB)
- **QR Code Buffer**: ~200 bytes
- **WiFiManager**: ~10 KB
- **Total RAM**: ~90 KB (ESP32 has 520 KB)
- **Flash Usage**: ~400 KB (ESP32 has 4 MB)

### Power Consumption
- **Active (updating display)**: ~150mA
- **WiFi connected idle**: ~80mA
- **WiFi AP mode**: ~120mA
- **Deep sleep** (not implemented): ~10µA

---

## Next Steps

### Add Features
1. **Reset Button**: Wire button to GPIO, hold during boot to clear WiFi
2. **Better Fonts**: Install Adafruit GFX library for nicer text
3. **Status LED**: Add LED to show WiFi status
4. **Web Dashboard**: Serve webpage showing device info
5. **OTA Updates**: Add WiFi firmware updates

### Optimize Display
1. **Partial Updates**: Use `EPD_init_Part()` for faster updates
2. **Custom Graphics**: Create proper UI mockup in image editor
3. **Bitmap Converter**: Convert images to byte arrays
4. **Font Library**: Add custom fonts for better text

### Add Your Application
```cpp
void loop() {
  // Keep WiFi alive
  if (WiFi.status() != WL_CONNECTED) {
    startConfigPortal();
  }

  // YOUR APPLICATION HERE
  // Examples:
  // - Weather display
  // - Calendar/schedule
  // - Sensor dashboard
  // - Price ticker
  // - E-reader
  // - Smart home control

  delay(1000);
}
```

---

## Success Criteria Checklist

- [ ] SimpleQRTest displays QR code correctly
- [ ] Phone can scan and open claude.ai link
- [ ] WiFi provisioning shows QR code on first boot
- [ ] Phone connects to Nook-XXXXXX AP
- [ ] Captive portal opens automatically
- [ ] Can select home WiFi and enter password
- [ ] ESP32 connects to home WiFi
- [ ] Display shows "WiFi Connected!" with IP
- [ ] After power cycle, automatically reconnects
- [ ] No QR code shown on subsequent boots (unless disconnected)

✅ **If all items checked, your WiFi provisioning is working perfectly!**
