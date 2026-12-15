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

  // Update current screen (draws to display if needed)
  screenManager.update();

  delay(50);  // Longer delay for E-ink refresh
}
