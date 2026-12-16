// #include <WiFi.h>
// #include <WiFiManager.h>
// #include <WebServer.h>
// #include <qrcode.h>
// #include "Display_EPD_W21_spi.h"
// #include "Display_EPD_W21.h"

// // WiFi Configuration
// WiFiManager wifiManager;
// WebServer server(80);

// // QR Code object
// QRCode qrcodeObj;

// // Display buffer for e-ink (920x680 pixels = 78,200 bytes)
// unsigned char displayBuffer[ALLSCREEN_BYTES];

// // Reset button pin (optional - set to -1 if not used)
// #define RESET_WIFI_PIN -1  // Change to actual pin number if you add a reset button

// void setup() {
//   // Initialize pins
//   pinMode(A14, INPUT);  //BUSY
//   pinMode(A15, OUTPUT); //RES
//   pinMode(A16, OUTPUT); //DC
//   pinMode(A17, OUTPUT); //CS
//   pinMode(18, OUTPUT); //SCL
//   pinMode(23, OUTPUT); //SDA

//   // Initialize reset button if configured
//   if (RESET_WIFI_PIN >= 0) {
//     pinMode(RESET_WIFI_PIN, INPUT_PULLUP);
//   }

//   Serial.begin(115200);
//   delay(1000);
//   Serial.println("=== ESP32 WiFi Provisioning with E-Ink Display ===");

//   // Initialize display
//   EPD_init();
//   Display_All_White();
//   EPD_sleep();

//   // Check if reset button is pressed (hold during boot to reset WiFi)
//   if (RESET_WIFI_PIN >= 0 && digitalRead(RESET_WIFI_PIN) == LOW) {
//     Serial.println("Reset button pressed - clearing WiFi credentials");
//     wifiManager.resetSettings();
//     displayMessage("WiFi Reset", "Credentials cleared", "Restarting...");
//     delay(2000);
//     ESP.restart();
//   }

//   // Check if we're already connected
//   if (WiFi.status() != WL_CONNECTED) {
//     Serial.println("Starting WiFi configuration mode...");
//     startConfigPortal();
//   } else {
//     Serial.print("Already connected to: ");
//     Serial.println(WiFi.SSID());
//     displayConnectedStatus();
//   }
// }

// void startConfigPortal() {
//   // Set custom AP name
//   String apName = "Nook-" + String((uint32_t)ESP.getEfuseMac(), HEX);

//   Serial.println("Starting Access Point: " + apName);
//   Serial.println("Connect to this AP and configure WiFi");

//   // Generate QR code for WiFi connection
//   // Format: WIFI:T:nopass;S:SSID;P:;;
//   String wifiString = "WIFI:T:nopass;S:" + apName + ";P:;;";

//   // Also generate QR for the config page URL
//   String configUrl = "http://192.168.4.1";

//   // Display QR code on e-ink
//   displayQRCode(wifiString.c_str(), "PAIR PHONE", "Scan to connect to WiFi", apName.c_str());

//   // Set custom callback for when entering config mode
//   wifiManager.setAPCallback(configModeCallback);

//   // Set custom save config callback
//   wifiManager.setSaveConfigCallback(saveConfigCallback);

//   // Start WiFi Manager with 5 minute timeout
//   wifiManager.setConfigPortalTimeout(300);

//   if (!wifiManager.startConfigPortal(apName.c_str())) {
//     Serial.println("Failed to connect or timeout reached");
//     displayError("Connection timeout. Restarting...");
//     delay(3000);
//     ESP.restart();
//   }

//   // If we get here, we're connected!
//   Serial.println("Connected to WiFi!");
//   displayConnectedStatus();
// }

// void displayQRCode(const char* text, const char* title, const char* subtitle, const char* footer) {
//   Serial.println("Generating QR code...");
//   Serial.print("Text: ");
//   Serial.println(text);

//   // Create byte array for QR code
//   // Version 6 can hold up to ~100 characters and is 41x41 modules
//   uint8_t qrcodeData[qrcode_getBufferSize(6)];

//   // Generate QR code
//   qrcode_initText(&qrcodeObj, qrcodeData, 6, ECC_MEDIUM, text);

//   Serial.print("QR code size: ");
//   Serial.print(qrcodeObj.size);
//   Serial.println("x");
//   Serial.println(qrcodeObj.size);

//   // Clear display buffer (0xFF = white)
//   memset(displayBuffer, 0xFF, ALLSCREEN_BYTES);

//   // Calculate scaling to fit QR code nicely on screen
//   // Target QR size: around 400x400 pixels in center
//   int scale = 400 / qrcodeObj.size;
//   if (scale < 4) scale = 4; // Minimum scale for readability
//   if (scale > 12) scale = 12; // Maximum scale

//   int qrPixelSize = qrcodeObj.size * scale;
//   int qrX = (920 - qrPixelSize) / 2; // Center horizontally
//   int qrY = 240; // Position vertically (leave room for title)

//   Serial.print("Scale: ");
//   Serial.println(scale);
//   Serial.print("QR pixel size: ");
//   Serial.println(qrPixelSize);

//   // Draw QR code with border
//   int border = 20; // White border around QR code

//   // Draw QR code modules
//   for (int y = 0; y < qrcodeObj.size; y++) {
//     for (int x = 0; x < qrcodeObj.size; x++) {
//       bool isBlack = qrcode_getModule(&qrcodeObj, x, y);

//       // Draw scaled pixel block
//       for (int dy = 0; dy < scale; dy++) {
//         for (int dx = 0; dx < scale; dx++) {
//           int pixelX = qrX + (x * scale) + dx;
//           int pixelY = qrY + (y * scale) + dy;

//           if (pixelX >= 0 && pixelX < 920 && pixelY >= 0 && pixelY < 680) {
//             setPixel(pixelX, pixelY, isBlack);
//           }
//         }
//       }
//     }
//   }

//   // Draw border rectangle around QR code
//   drawRect(qrX - border, qrY - border,
//            qrPixelSize + border*2, qrPixelSize + border*2, false);

//   // Add text labels (simple version - you can enhance with proper fonts)
//   // Title at top
//   drawTextLarge(title, 920/2 - strlen(title)*6, 100);

//   // Subtitle
//   drawTextSmall(subtitle, 920/2 - strlen(subtitle)*5, 180);

//   // Footer below QR code
//   drawTextSmall(footer, 920/2 - strlen(footer)*5, qrY + qrPixelSize + 60);

//   // Display on e-ink
//   Serial.println("Updating display...");
//   EPD_init();
//   PIC_display(displayBuffer);
//   EPD_sleep();
//   Serial.println("Display updated!");
// }

// void setPixel(int x, int y, bool black) {
//   if (x < 0 || x >= 920 || y < 0 || y >= 680) return;

//   int byteIndex = (y * 920 + x) / 8;
//   int bitIndex = 7 - (x % 8);

//   if (black) {
//     displayBuffer[byteIndex] &= ~(1 << bitIndex);
//   } else {
//     displayBuffer[byteIndex] |= (1 << bitIndex);
//   }
// }

// void drawRect(int x, int y, int w, int h, bool fill) {
//   if (fill) {
//     for (int j = 0; j < h; j++) {
//       for (int i = 0; i < w; i++) {
//         setPixel(x + i, y + j, true);
//       }
//     }
//   } else {
//     // Draw border only
//     for (int i = 0; i < w; i++) {
//       setPixel(x + i, y, true);
//       setPixel(x + i, y + h - 1, true);
//     }
//     for (int j = 0; j < h; j++) {
//       setPixel(x, y + j, true);
//       setPixel(x + w - 1, y + j, true);
//     }
//   }
// }

// void drawTextLarge(const char* text, int x, int y) {
//   // Simple 8x16 bitmap font for large text
//   // This is a very basic implementation - replace with proper font library for better results
//   int len = strlen(text);
//   for (int i = 0; i < len; i++) {
//     char c = text[i];
//     // Draw simple character representation (8x16 pixels)
//     for (int row = 0; row < 16; row++) {
//       for (int col = 0; col < 8; col++) {
//         // Simple pattern - just for demonstration
//         bool pixel = ((row > 2 && row < 14) && (col > 1 && col < 7));
//         if (c == ' ') pixel = false;
//         setPixel(x + (i * 10) + col, y + row, pixel);
//       }
//     }
//   }
// }

// void drawTextSmall(const char* text, int x, int y) {
//   // Simple 6x8 bitmap font for small text
//   int len = strlen(text);
//   for (int i = 0; i < len; i++) {
//     char c = text[i];
//     for (int row = 0; row < 8; row++) {
//       for (int col = 0; col < 6; col++) {
//         // Simple pattern
//         bool pixel = ((row > 1 && row < 7) && (col > 0 && col < 5));
//         if (c == ' ') pixel = false;
//         setPixel(x + (i * 8) + col, y + row, pixel);
//       }
//     }
//   }
// }

// void displayConnectedStatus() {
//   Serial.println("Displaying connected status...");

//   // Clear display buffer
//   memset(displayBuffer, 0xFF, ALLSCREEN_BYTES);

//   // Draw checkmark or connected icon (simple box for now)
//   int centerX = 460;
//   int centerY = 250;
//   drawRect(centerX - 50, centerY - 50, 100, 100, false);

//   // Draw connected message
//   String ssidStr = WiFi.SSID();
//   String ipStr = WiFi.localIP().toString();

//   drawTextLarge("WiFi Connected!", centerX - 100, 150);
//   drawTextSmall("Network:", centerX - 40, 380);
//   drawTextSmall(ssidStr.c_str(), centerX - ssidStr.length()*4, 400);
//   drawTextSmall("IP Address:", centerX - 50, 430);
//   drawTextSmall(ipStr.c_str(), centerX - ipStr.length()*4, 450);

//   EPD_init();
//   PIC_display(displayBuffer);
//   EPD_sleep();
// }

// void displayMessage(const char* title, const char* message, const char* footer) {
//   memset(displayBuffer, 0xFF, ALLSCREEN_BYTES);

//   drawTextLarge(title, 460 - strlen(title)*5, 300);
//   drawTextSmall(message, 460 - strlen(message)*4, 350);
//   if (footer != nullptr) {
//     drawTextSmall(footer, 460 - strlen(footer)*4, 380);
//   }

//   EPD_init();
//   PIC_display(displayBuffer);
//   EPD_sleep();
// }

// void displayError(const char* message) {
//   displayMessage("Error", message, nullptr);
// }

// void configModeCallback(WiFiManager *myWiFiManager) {
//   Serial.println("Entered config mode");
//   Serial.println(WiFi.softAPIP());
//   Serial.println(myWiFiManager->getConfigPortalSSID());
// }

// void saveConfigCallback() {
//   Serial.println("WiFi configuration saved!");
// }

// void loop() {
//   // Keep WiFi alive
//   if (WiFi.status() != WL_CONNECTED) {
//     Serial.println("WiFi disconnected! Restarting config portal...");
//     startConfigPortal();
//   }

//   // Your main application code here
//   delay(1000);
//   Serial.print(".");
// }
