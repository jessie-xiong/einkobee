//=============================================================================
// Display Helper - E-Ink display drawing functions
//=============================================================================

#ifndef DISPLAY_HELPER_H
#define DISPLAY_HELPER_H

#include "Arduino.h"
#include "Graphics.h"
#include "Font.h"

// Forward declarations for EPD functions
extern void EPD_init(void);
extern void EPD_sleep(void);
extern void EPD_init_Part(void);
extern void EPD_update(void);
extern void Display_All_White(void);
extern void Display_All_Black(void);
extern void PIC_display(const unsigned char* picData);
extern void PIC_display_Part_ALL(const unsigned char *bytes1, const unsigned char *bytes2);

// Display dimensions for GDEH0576T81 (PHYSICAL)
#define DISPLAY_WIDTH  920
#define DISPLAY_HEIGHT 680
// Note: SCREEN_WIDTH/HEIGHT in Graphics.h are LOGICAL (680x920 vertical)

class DisplayHelper {
public:
  //===========================================================================
  // Initialize display
  //===========================================================================
  static void init() {
    Serial.println("DisplayHelper: Initializing E-Ink display...");
    EPD_init();
    Display_All_White(); // Clear screen
    EPD_sleep();
    Serial.println("DisplayHelper: Display initialized");
  }

  //===========================================================================
  // Clear display (white)
  //===========================================================================
  static void clear() {
    Serial.println("DisplayHelper: Clearing display...");
    EPD_init();
    Display_All_White();
    EPD_sleep();
  }

  //===========================================================================
  // Fill display (black)
  //===========================================================================
  static void fill() {
    Serial.println("DisplayHelper: Filling display...");
    EPD_init();
    Display_All_Black();
    EPD_sleep();
  }

  //===========================================================================
  // Draw text at position (placeholder - needs bitmap font implementation)
  //===========================================================================
  static void drawText(int x, int y, const char* text) {
    // TODO: Implement bitmap font rendering
    Serial.print("DisplayHelper: Would draw text at (");
    Serial.print(x);
    Serial.print(", ");
    Serial.print(y);
    Serial.print("): ");
    Serial.println(text);
  }

  //===========================================================================
  // Draw large number (for temperature display)
  //===========================================================================
  static void drawLargeNumber(int x, int y, int number) {
    // TODO: Implement large digit rendering
    Serial.print("DisplayHelper: Would draw large number at (");
    Serial.print(x);
    Serial.print(", ");
    Serial.print(y);
    Serial.print("): ");
    Serial.println(number);
  }

  //===========================================================================
  // Draw rectangle
  //===========================================================================
  static void drawRect(int x, int y, int width, int height, bool fill = false) {
    // TODO: Implement rectangle drawing
    Serial.print("DisplayHelper: Would draw rect at (");
    Serial.print(x);
    Serial.print(", ");
    Serial.print(y);
    Serial.print(") size ");
    Serial.print(width);
    Serial.print("x");
    Serial.println(height);
  }

  //===========================================================================
  // Display frame buffer on screen (PARTIAL REFRESH)
  //===========================================================================
  // Vendor rule: a full refresh at least every 5 partial updates, to clear ghosting.
  static const int FULL_REFRESH_EVERY = 5;
  // Deep-sleep the panel this long after the last update; it must not stay powered (vendor: shortens life).
  // Sleeping after every update instead would cost ~234 ms each time.
  static const unsigned long POWER_OFF_AFTER_MS = 3000;

  static bool& poweredOn() { static bool on = true; return on; }  // setup() leaves the panel on after EPD_init_Part()
  static unsigned long& lastUpdateMs() { static unsigned long t = 0; return t; }

  //===========================================================================
  // Call from loop(): deep-sleeps the panel once it has been idle.
  //===========================================================================
  static void idle() {
    if (poweredOn() && millis() - lastUpdateMs() > POWER_OFF_AFTER_MS) {
      EPD_sleep();
      poweredOn() = false;
      Serial.println("DisplayHelper: Panel asleep (idle)");
    }
  }

  //===========================================================================
  // Full refresh of the current frame buffer (flashes; clears ghosting).
  // Leaves the panel in partial mode, powered off, ready for displayBuffer().
  //===========================================================================
  static void fullRefresh() {
    unsigned long startTime = millis();
    EPD_init();
    PIC_display(Graphics::getBuffer());
    EPD_sleep();
    EPD_init_Part();  // ends powered on
    poweredOn() = true;
    lastUpdateMs() = millis();
    Graphics::copyToPrevBuffer();
    Serial.print("DisplayHelper: Full refresh took ");
    Serial.print(millis() - startTime);
    Serial.println(" ms");
  }

  //===========================================================================
  // Display frame buffer on screen (PARTIAL REFRESH, full every Nth update)
  //===========================================================================
  static void displayBuffer() {
    static int partialCount = 0;
    if (++partialCount >= FULL_REFRESH_EVERY) {
      partialCount = 0;
      fullRefresh();
      return;
    }

    Serial.println("DisplayHelper: Sending buffer to display (PARTIAL REFRESH)...");

    unsigned long startTime = millis();

    // Panel stays in partial mode between updates; idle() puts it to sleep when updates stop.
    // Panel stays in partial mode between updates; idle() puts it to sleep when updates stop.
    if (!poweredOn()) {
      EPD_init_Part();
      poweredOn() = true;
    }
    PIC_display_Part_ALL(Graphics::getPrevBuffer(), Graphics::getBuffer());
    lastUpdateMs() = millis();

    unsigned long endTime = millis();
    unsigned long duration = endTime - startTime;

    // Copy current to previous for next update
    Graphics::copyToPrevBuffer();

    Serial.print("DisplayHelper: Buffer displayed (partial refresh took ");
    Serial.print(duration);
    Serial.println(" ms)");
  }


  //===========================================================================
  // Test pattern - SIMPLE "HELLO" test to figure out orientation
  //===========================================================================
  static void testPattern() {
    Serial.println("DisplayHelper: Simple HELLO test...");

    // Initialize graphics if not already
    if (!Graphics::init()) {
      Serial.println("ERROR: Graphics initialization failed!");
      return;
    }

    // Clear buffer to white
    Graphics::clearBuffer();

    // Draw HELLO in the center, large size
    Font::drawString(300, 300, "HELLO", 5, true);

    Serial.println("Buffer ready - 'HELLO' drawn at center");

    // Send buffer to display
    displayBuffer();

    Serial.println("Test complete! Check if HELLO is readable");
    Serial.println("Tell me: Is it readable? Backwards? Upside down?");
  }
};

#endif
