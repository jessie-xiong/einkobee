//=============================================================================
// Mode Screen - Select system mode (HEAT/COOL/OFF)
//=============================================================================

#ifndef MODE_SCREEN_H
#define MODE_SCREEN_H

#include "Screen.h"
#include "ScreenManager.h"
#include "ThermostatState.h"
#include "Graphics.h"
#include "Font.h"
#include "DisplayHelper.h"
#include "NookCharacters.h"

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
    Serial.println("ModeScreen: Drawing (VERTICAL 680x920)...");

    // Clear buffer
    Graphics::clearBuffer();

    // Center the header
    int headerWidth = Font::getStringWidth("SYSTEM MODE", 2);
    int headerX = (SCREEN_WIDTH - headerWidth) / 2;
    Font::drawString(headerX, 50, "SYSTEM MODE", 2, true);

    // Draw 3 mode options horizontally
    int startX = 80;
    int spacing = 180;
    int optionY = 160;

    for (int i = 0; i < MODE_COUNT; i++) {
      int itemX = startX + (i * spacing);

      // Draw selection box if selected
      if (i == selectedMode) {
        int textWidth = Font::getStringWidth(modeNames[i], 1);
        Graphics::drawRoundRect(itemX - 15, optionY - 33, textWidth + 30, 45, 10, true);
      }

      // Draw mode name
      Font::drawString(itemX, optionY, modeNames[i], 1, true);
    }

    // Draw current character
    const unsigned char* characterBitmap = getCharacterBitmap(thermostatState.character, false);
    int charX = SCREEN_WIDTH / 2 - (CHARACTER_WIDTH / 2);
    int charY = 350;
    Graphics::drawBitmap(charX, charY, characterBitmap, CHARACTER_WIDTH, CHARACTER_HEIGHT, true);

    // Draw description of selected mode
    int descX = SCREEN_WIDTH / 2 - (Font::getStringWidth(modeDescriptions[selectedMode], 1) / 2);
    Font::drawString(descX, 630, modeDescriptions[selectedMode], 1, true);

    // Draw current mode indicator centered
    int currentLabelWidth = Font::getStringWidth("current:", 1);
    int currentValueWidth = Font::getStringWidth(modeNames[thermostatState.systemMode], 1);
    int totalWidth = currentLabelWidth + 10 + currentValueWidth;
    int currentStartX = (SCREEN_WIDTH - totalWidth) / 2;
    Font::drawString(currentStartX, 730, "current:", 1, true);
    Font::drawString(currentStartX + currentLabelWidth + 10, 730, modeNames[thermostatState.systemMode], 1, true);

    // Bottom buttons
    int menuY = SCREEN_HEIGHT - 60;
    Font::drawString(50, menuY, "back", 1, true);
    Font::drawString(200, menuY, "< prev", 1, true);
    Font::drawString(400, menuY, "next >", 1, true);
    Font::drawString(SCREEN_WIDTH - 100, menuY, "apply", 1, true);

    // Send to display
    DisplayHelper::displayBuffer();
    Serial.println("ModeScreen: Display updated!");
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
