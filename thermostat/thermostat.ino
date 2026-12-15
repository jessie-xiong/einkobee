//=============================================================================
// Nook Thermostat - Main File
// E-Ink Thermostat UI Framework
//=============================================================================

#include "Display_EPD_W21_spi.h"
#include "Display_EPD_W21.h"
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

  // Initialize E-Ink display
  Serial.println("Initializing E-Ink display...");
  Serial.println("About to run test pattern - watch display!");
  delay(1000);

  DisplayHelper::testPattern(); // Show test pattern

  Serial.println("E-Ink display test complete!");
  Serial.println("Did you see the display flash black then white?");

  // Initialize screen manager and show home screen
  screenManager.init();
  screenManager.pushScreen(new HomeScreen());

  Serial.println("=== Ready! ===");
  Serial.println("Commands: a=Left/Back, s=Down/Prev, d=Up/Next, f=Right/OK");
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
  }

  // Update current screen (for animations, timers, etc.)
  screenManager.update();

  delay(10);
}
