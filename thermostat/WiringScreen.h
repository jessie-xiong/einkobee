//=============================================================================
// Wiring Screen - Configure HVAC terminals
//=============================================================================

#ifndef WIRING_SCREEN_H
#define WIRING_SCREEN_H

#include "Screen.h"
#include "ScreenManager.h"
#include "ThermostatState.h"
#include "Graphics.h"
#include "Font.h"
#include "DisplayHelper.h"
#include "NookCharacters.h"

class WiringScreen : public Screen {
private:
  int selectedTerminal; // 0=G, 1=Y1, 2=W2

  static const int TERMINAL_COUNT = 3;
  const char* terminalLabels[TERMINAL_COUNT] = {
    "G",
    "Y1",
    "W2   "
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
    Serial.println("WiringScreen: Drawing (VERTICAL 680x920)...");

    // Clear buffer
    Graphics::clearBuffer();

    // Center the headers
    int headerWidth = Font::getStringWidth("WIRING", 2);
    int headerX = (SCREEN_WIDTH - headerWidth) / 2;
    Font::drawString(headerX, 50, "WIRING", 2, true);

    int subHeaderWidth = Font::getStringWidth("SELECT TERMINALS", 1);
    int subHeaderX = (SCREEN_WIDTH - subHeaderWidth) / 2;
    Font::drawString(subHeaderX, 90, "SELECT TERMINALS", 1, true);

    // Get current wiring state
    bool* terminals[TERMINAL_COUNT] = {
      &thermostatState.wiringG,
      &thermostatState.wiringY1,
      &thermostatState.wiringW2
    };

    // Draw 3 terminal options vertically
    int startY = 160;
    int spacing = 80;

    for (int i = 0; i < TERMINAL_COUNT; i++) {
      int itemY = startY + (i * spacing);
      bool isSelected = (i == selectedTerminal);
      bool isEnabled = *terminals[i];

      // Draw selection box if selected
      if (isSelected) {
        Graphics::drawRoundRect(50, itemY - 58, SCREEN_WIDTH - 100, 85, 10, true);
      }

      // Draw terminal label and name
      Font::drawString(70, itemY + 5, terminalLabels[i], 1, true);
      Font::drawString(140, itemY + 5, terminalNames[i], 1, true);

      // Draw status
      Font::drawString(400, itemY + 5, isEnabled ? "[ON]" : "[OFF]", 1, true);
    }

    // Draw current character
    const unsigned char* characterBitmap = getCharacterBitmap(thermostatState.character, false);
    int charX = SCREEN_WIDTH / 2 - (CHARACTER_WIDTH / 2);
    int charY = 480;
    Graphics::drawBitmap(charX, charY, characterBitmap, CHARACTER_WIDTH, CHARACTER_HEIGHT, true);

    // Draw instruction
    Font::drawString(60, 750, "Press OK to toggle", 1, true);
//    Font::drawString(260, 750, terminalLabels[selectedTerminal], 1, true);

    // Bottom buttons
    int menuY = SCREEN_HEIGHT - 60;
    Font::drawString(50, menuY, "cancel", 1, true);
    Font::drawString(200, menuY, "< prev", 1, true);
    Font::drawString(400, menuY, "next >", 1, true);
    Font::drawString(SCREEN_WIDTH - 140, menuY, "toggle", 1, true);

    // Send to display
    DisplayHelper::displayBuffer();
    Serial.println("WiringScreen: Display updated!");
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
