// // Simple QR Code Test for E-Ink Display
// // Upload this first to test your display and QR code library

// #include <qrcode.h>
// #include "Display_EPD_W21_spi.h"
// #include "Display_EPD_W21.h"

// // Display buffer for e-ink (920x680 pixels = 78,200 bytes)
// unsigned char displayBuffer[ALLSCREEN_BYTES];

// // QR Code object
// QRCode qrcodeObj;

// void setup() {
//   // Initialize pins
//   pinMode(A14, INPUT);  //BUSY
//   pinMode(A15, OUTPUT); //RES
//   pinMode(A16, OUTPUT); //DC
//   pinMode(A17, OUTPUT); //CS
//   pinMode(18, OUTPUT); //SCL
//   pinMode(23, OUTPUT); //SDA

//   Serial.begin(115200);
//   delay(1000);
//   Serial.println("=== Simple QR Code Test ===");

//   // Initialize display
//   Serial.println("Initializing display...");
//   EPD_init();
//   Display_All_White();
//   EPD_sleep();
//   delay(1000);

//   // Generate and display QR code
//   Serial.println("Generating QR code...");
//   displayTestQR();

//   Serial.println("Test complete! Check your display.");
// }

// void displayTestQR() {
//   // Test with a simple URL
//   const char* testUrl = "https://claude.ai";

//   Serial.print("Creating QR code for: ");
//   Serial.println(testUrl);

//   // Create byte array for QR code (version 3 for short URLs)
//   uint8_t qrcodeData[qrcode_getBufferSize(3)];

//   // Generate QR code
//   qrcode_initText(&qrcodeObj, qrcodeData, 3, ECC_LOW, testUrl);

//   Serial.print("QR code size: ");
//   Serial.print(qrcodeObj.size);
//   Serial.println(" modules");

//   // Clear display buffer (0xFF = white)
//   memset(displayBuffer, 0xFF, ALLSCREEN_BYTES);

//   // Calculate scaling and position
//   int scale = 10; // Each QR module = 10x10 pixels
//   int qrPixelSize = qrcodeObj.size * scale;
//   int qrX = (920 - qrPixelSize) / 2; // Center horizontally
//   int qrY = (680 - qrPixelSize) / 2; // Center vertically

//   Serial.print("QR pixel size: ");
//   Serial.print(qrPixelSize);
//   Serial.println("x");
//   Serial.println(qrPixelSize);

//   // Draw QR code
//   Serial.println("Drawing QR code...");
//   for (int y = 0; y < qrcodeObj.size; y++) {
//     for (int x = 0; x < qrcodeObj.size; x++) {
//       bool isBlack = qrcode_getModule(&qrcodeObj, x, y);

//       // Draw scaled pixel block
//       for (int dy = 0; dy < scale; dy++) {
//         for (int dx = 0; dx < scale; dx++) {
//           int pixelX = qrX + (x * scale) + dx;
//           int pixelY = qrY + (y * scale) + dy;
//           setPixel(pixelX, pixelY, isBlack);
//         }
//       }
//     }
//   }

//   // Draw a border around the QR code
//   drawBorder(qrX - 10, qrY - 10, qrPixelSize + 20, qrPixelSize + 20);

//   // Update display
//   Serial.println("Updating e-ink display...");
//   EPD_init();
//   PIC_display(displayBuffer);
//   EPD_sleep();

//   Serial.println("Done! Scan the QR code with your phone's camera.");
//   Serial.println("It should open https://claude.ai");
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

// void drawBorder(int x, int y, int w, int h) {
//   // Draw rectangle border
//   for (int i = 0; i < w; i++) {
//     setPixel(x + i, y, true);           // Top
//     setPixel(x + i, y + h - 1, true);   // Bottom
//   }
//   for (int j = 0; j < h; j++) {
//     setPixel(x, y + j, true);           // Left
//     setPixel(x + w - 1, y + j, true);   // Right
//   }
// }

// void loop() {
//   // Nothing to do - QR code is displayed
//   delay(1000);
// }
