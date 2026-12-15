//=============================================================================
// Mode Screen - Select system mode (HEAT/COOL/OFF)
//=============================================================================

#ifndef MODE_SCREEN_H
#define MODE_SCREEN_H

#include "Screen.h"
#include "ScreenManager.h"
#include "ThermostatState.h"

class ModeScreen : public Screen {
private:
  int selectedMode; // 0=HEAT, 1=COOL, 2=OFF

  static const int MODE_COUNT = 3;
  const char* modeNames[MODE_COUNT] = {
    "HEAT",
    "COOL",
    "OFF"
  };

  const char* modeIcons[MODE_COUNT] = {
    "☀",  // Sun for HEAT
    "❄",  // Snowflake for COOL
    "⏻"   // Power symbol for OFF
  };

  const char* modeDescriptions[MODE_COUNT] = {
    "Heats when below target.",
    "Cools when above target.",
    "System is off."
  };

public:
  ModeScreen() : selectedMode(thermostatState.systemMode) {}

  //===========================================================================
  void onEnter() override {
    Serial.println("=== Mode Screen ===");
  }

  //===========================================================================
  void draw() override {
    Serial.println("\n╔═══════════════════════════════════════════════╗");
    Serial.print("║  SYSTEM MODE");

    // Show current mode in top right
    Serial.print("                    ■ ");
    Serial.print(modeNames[thermostatState.systemMode]);

    // Add padding
    int padding = 11 - strlen(modeNames[thermostatState.systemMode]);
    for (int i = 0; i < padding; i++) Serial.print(" ");
    Serial.println("║");

    Serial.println("╠═══════════════════════════════════════════════╣");
    Serial.println("║                                               ║");

    // Draw mode options horizontally
    Serial.print("║        ");
    for (int i = 0; i < MODE_COUNT; i++) {
      Serial.print(modeIcons[i]);
      Serial.print("         ");
    }
    Serial.println("    ║");

    Serial.print("║      ");
    for (int i = 0; i < MODE_COUNT; i++) {
      Serial.print(modeNames[i]);

      // Add spacing based on name length
      int spaces = 10 - strlen(modeNames[i]);
      for (int j = 0; j < spaces; j++) Serial.print(" ");
    }
    Serial.println("║");

    // Draw selection arrow
    Serial.print("║      ");
    for (int i = 0; i < MODE_COUNT; i++) {
      if (i == selectedMode) {
        Serial.print("  ▲  ");
      } else {
        Serial.print("     ");
      }
      Serial.print("     ");
    }
    Serial.println("║");

    Serial.println("║                                               ║");
    Serial.println("║                   (ᵔᴥᵔ)                      ║");
    Serial.println("║                                               ║");

    // Show description of selected mode
    Serial.print("║           ");
    Serial.print(modeDescriptions[selectedMode]);

    // Add padding
    padding = 34 - strlen(modeDescriptions[selectedMode]);
    for (int i = 0; i < padding; i++) Serial.print(" ");
    Serial.println("║");

    Serial.println("║                                               ║");
    Serial.println("╠═══════════════════════════════════════════════╣");
    Serial.println("║  BACK      < PREV      NEXT >         APPLY   ║");
    Serial.println("╚═══════════════════════════════════════════════╝");
    Serial.println();
    Serial.print("Selected: ");
    Serial.print(modeNames[selectedMode]);
    Serial.print(" (Current: ");
    Serial.print(modeNames[thermostatState.systemMode]);
    Serial.println(")");
    Serial.println("Press: a=BACK  s=PREV  d=NEXT  f=APPLY");
    Serial.println();
  }

  //===========================================================================
  bool onButtonA(ScreenManager* manager) override {
    // Cancel - go back without saving
    Serial.println("Cancelled - mode not changed");
    manager->popScreen();
    return true;
  }

  //===========================================================================
  bool onButtonS(ScreenManager* manager) override {
    // Previous mode
    selectedMode--;
    if (selectedMode < 0) {
      selectedMode = MODE_COUNT - 1; // Wrap around
    }

    Serial.print("Previous -> ");
    Serial.println(modeNames[selectedMode]);
    return true;
  }

  //===========================================================================
  bool onButtonD(ScreenManager* manager) override {
    // Next mode
    selectedMode++;
    if (selectedMode >= MODE_COUNT) {
      selectedMode = 0; // Wrap around
    }

    Serial.print("Next -> ");
    Serial.println(modeNames[selectedMode]);
    return true;
  }

  //===========================================================================
  bool onButtonF(ScreenManager* manager) override {
    // Apply - save the mode change
    Serial.print("Applying mode: ");
    Serial.println(modeNames[selectedMode]);

    // TODO: Actually apply the mode change to thermostat state
    thermostatState.systemMode = selectedMode;

    Serial.println("Mode saved! Returning to menu...");
    manager->popScreen();
    return true;
  }
};

#endif
