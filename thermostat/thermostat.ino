//=============================================================================
// Nook Thermostat - Main File
// E-Ink Thermostat UI Framework
//=============================================================================

#include "Display_EPD_W21_spi.h"
#include "Display_EPD_W21.h"
#include "Graphics.h"
#include "Font.h"
#include "DisplayHelper.h"
#include "ThermostatState.h"
#include "ScreenManager.h"
#include "ButtonHandler.h"
#include "HomeScreen.h"

// Global objects
ThermostatState thermostatState;
ScreenManager screenManager;
ButtonHandler buttonHandler;

//=============================================================================
void setup() {
  // Initialize serial for debugging and button input
  Serial.begin(115200);
  delay(1000);

  Serial.println("=== Nook Thermostat Starting ===");

  // Initialize display pins
  pinMode(A14, INPUT);  //BUSY
  pinMode(A15, OUTPUT); //RES
  pinMode(A16, OUTPUT); //DC
  pinMode(A17, OUTPUT); //CS
  pinMode(18, OUTPUT);  //SCL
  pinMode(23, OUTPUT);  //SDA

  Serial.println("Display pins initialized");

  // Initialize graphics system
  Serial.println("Initializing graphics...");
  if (!Graphics::init()) {
    Serial.println("ERROR: Graphics init failed!");
  }

  // Initialize E-Ink display - FULL REFRESH FIRST to clear screen to white
  Serial.println("Clearing display...");
  EPD_init();
  Display_All_White();
  EPD_sleep();
  Serial.println("Display cleared!");

  // Now switch to PARTIAL REFRESH MODE for fast updates
  Serial.println("Enabling partial refresh mode...");
  EPD_init_Part();
  Serial.println("Partial refresh enabled!");

  // Initialize screen manager and show home screen
  screenManager.init();
  screenManager.pushScreen(new HomeScreen());

  Serial.println("=== Ready! ===");
  Serial.println("Commands: a=Left/Back, s=Down/Prev, d=Up/Next, f=Right/OK");
  Serial.println("Test: r=Refresh current screen (no stack operations)");
  Serial.println();
}

//=============================================================================
void loop() {
  // Check for button input from serial
  if (Serial.available() > 0) {
    char cmd = Serial.read();

    // Convert to lowercase
    if (cmd >= 'A' && cmd <= 'Z') {
      cmd = cmd + 32;
    }

    // Handle button press
    if (cmd == 'a' || cmd == 's' || cmd == 'd' || cmd == 'f') {
      Serial.print("Button pressed: ");
      Serial.println(cmd);

      buttonHandler.handleButton(cmd, &screenManager);
    }
    // Test: refresh current screen without any stack operations
    else if (cmd == 'r') {
      Serial.println("=== REFRESH TEST (bypassing screen manager) ===");
      unsigned long testStart = millis();

      // Just redraw current screen directly
      screenManager.getCurrentScreen()->draw();

      unsigned long testEnd = millis();
      Serial.print("Total time (draw + display): ");
      Serial.print(testEnd - testStart);
      Serial.println(" ms");
      Serial.println("(Check DisplayHelper timing above for display-only time)");
    }
  }

  // Update current screen (draws to display if needed)
  screenManager.update();

  delay(50);  // Longer delay for E-ink refresh
}
