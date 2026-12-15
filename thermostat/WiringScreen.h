//=============================================================================
// Wiring Screen - Configure HVAC terminals
//=============================================================================

#ifndef WIRING_SCREEN_H
#define WIRING_SCREEN_H

#include "Screen.h"
#include "ScreenManager.h"
#include "ThermostatState.h"

class WiringScreen : public Screen {
private:
  int selectedTerminal; // 0=G, 1=Y1, 2=W2

  static const int TERMINAL_COUNT = 3;
  const char* terminalLabels[TERMINAL_COUNT] = {
    "G",
    "Y1",
    "W2"
  };

  const char* terminalNames[TERMINAL_COUNT] = {
    "Fan",
    "Cool",
    "Heating"
  };

public:
  WiringScreen() : selectedTerminal(0) {}

  //===========================================================================
  void onEnter() override {
    Serial.println("=== Wiring Screen ===");
  }

  //===========================================================================
  void draw() override {
    Serial.println("\n╔═══════════════════════════════════════════════╗");
    Serial.print("║  WIRING SETUP");
    Serial.println("                        ■ 2 / 3   ║");
    Serial.println("╠═══════════════════════════════════════════════╣");
    Serial.println("║                                               ║");
    Serial.println("║      SELECT THE TERMINALS YOU USE             ║");
    Serial.println("║                                               ║");

    // Get current wiring state
    bool* terminals[TERMINAL_COUNT] = {
      &thermostatState.wiringG,
      &thermostatState.wiringY1,
      &thermostatState.wiringW2
    };

    // Draw each terminal
    for (int i = 0; i < TERMINAL_COUNT; i++) {
      bool isSelected = (i == selectedTerminal);
      bool isEnabled = *terminals[i];

      // Draw box around selected terminal
      if (isSelected) {
        Serial.print("║  ┌───────────────────────────────────────────┐  ║");
      } else {
        Serial.print("║  │                                           │  ║");
      }
      Serial.println();

      // Draw terminal info
      Serial.print("║  │ ");
      Serial.print(terminalLabels[i]);

      // Pad label
      int labelPad = 4 - strlen(terminalLabels[i]);
      for (int j = 0; j < labelPad; j++) Serial.print(" ");

      Serial.print(terminalNames[i]);

      // Add padding
      int namePad = 23 - strlen(terminalNames[i]);
      for (int j = 0; j < namePad; j++) Serial.print(" ");

      Serial.print(isEnabled ? "    SELECTED" : "NOT SELECTED");
      Serial.println(" │  ║");

      if (isSelected) {
        Serial.print("║  └───────────────────────────────────────────┘  ║");
      } else {
        Serial.print("║  │                                           │  ║");
      }
      Serial.println();
    }

    Serial.println("║                                               ║");
    Serial.println("║                   (ᵔᴥᵔ)                      ║");
    Serial.println("║                                               ║");

    // Instruction text
    Serial.print("║           Press OK to toggle ");
    Serial.print(terminalLabels[selectedTerminal]);
    Serial.print(".");

    int pad = 11 - strlen(terminalLabels[selectedTerminal]);
    for (int i = 0; i < pad; i++) Serial.print(" ");
    Serial.println("║");

    Serial.println("║                                               ║");
    Serial.println("╠═══════════════════════════════════════════════╣");
    Serial.println("║  CANCEL    < PREV      NEXT >        TOGGLE   ║");
    Serial.println("╚═══════════════════════════════════════════════╝");
    Serial.println();
    Serial.print("Selected: ");
    Serial.print(terminalLabels[selectedTerminal]);
    Serial.print(" (");
    Serial.print(terminalNames[selectedTerminal]);
    Serial.print(") - ");
    Serial.println(*terminals[selectedTerminal] ? "SELECTED" : "NOT SELECTED");
    Serial.println("Press: a=CANCEL  s=PREV  d=NEXT  f=TOGGLE");
    Serial.println();
  }

  //===========================================================================
  bool onButtonA(ScreenManager* manager) override {
    // Cancel - go back without saving
    Serial.println("Cancelled - wiring not changed");
    manager->popScreen();
    return true;
  }

  //===========================================================================
  bool onButtonS(ScreenManager* manager) override {
    // Previous terminal
    selectedTerminal--;
    if (selectedTerminal < 0) {
      selectedTerminal = TERMINAL_COUNT - 1; // Wrap around
    }

    Serial.print("Previous -> ");
    Serial.print(terminalLabels[selectedTerminal]);
    Serial.print(" (");
    Serial.print(terminalNames[selectedTerminal]);
    Serial.println(")");
    return true;
  }

  //===========================================================================
  bool onButtonD(ScreenManager* manager) override {
    // Next terminal
    selectedTerminal++;
    if (selectedTerminal >= TERMINAL_COUNT) {
      selectedTerminal = 0; // Wrap around
    }

    Serial.print("Next -> ");
    Serial.print(terminalLabels[selectedTerminal]);
    Serial.print(" (");
    Serial.print(terminalNames[selectedTerminal]);
    Serial.println(")");
    return true;
  }

  //===========================================================================
  bool onButtonF(ScreenManager* manager) override {
    // Toggle selected terminal
    bool* terminals[TERMINAL_COUNT] = {
      &thermostatState.wiringG,
      &thermostatState.wiringY1,
      &thermostatState.wiringW2
    };

    *terminals[selectedTerminal] = !*terminals[selectedTerminal];

    Serial.print("Toggled ");
    Serial.print(terminalLabels[selectedTerminal]);
    Serial.print(" -> ");
    Serial.println(*terminals[selectedTerminal] ? "SELECTED" : "NOT SELECTED");

    return true;
  }
};

#endif
