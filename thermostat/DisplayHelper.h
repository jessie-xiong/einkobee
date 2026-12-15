//=============================================================================
// Display Helper - E-Ink display drawing functions
//=============================================================================

#ifndef DISPLAY_HELPER_H
#define DISPLAY_HELPER_H

#include "Arduino.h"

// Forward declarations for EPD functions
extern void EPD_init(void);
extern void EPD_sleep(void);
extern void Display_All_White(void);
extern void Display_All_Black(void);

// Display dimensions for GDEH0576T81
#define DISPLAY_WIDTH  920
#define DISPLAY_HEIGHT 680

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
  // Test pattern - draw something visible
  //===========================================================================
  static void testPattern() {
    Serial.println("DisplayHelper: Drawing test pattern...");

    Serial.println("Step 1: Calling EPD_init()...");
    EPD_init();
    Serial.println("Step 2: EPD_init() complete");

    // For now, just alternate white/black to show it's working
    Serial.println("Step 3: Calling Display_All_Black()...");
    Display_All_Black();
    Serial.println("Step 4: Display should be BLACK now - waiting 2 seconds...");
    delay(2000);

    Serial.println("Step 5: Calling Display_All_White()...");
    Display_All_White();
    Serial.println("Step 6: Display should be WHITE now");

    Serial.println("Step 7: Calling EPD_sleep()...");
    EPD_sleep();
    Serial.println("DisplayHelper: Test pattern complete");
  }
};

#endif
