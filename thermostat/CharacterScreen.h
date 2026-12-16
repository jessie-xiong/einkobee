//=============================================================================
// Character Screen - Select display character (NOOK/PIP/BUZZ)
//=============================================================================

#ifndef CHARACTER_SCREEN_H
#define CHARACTER_SCREEN_H

#include "Screen.h"
#include "ScreenManager.h"
#include "ThermostatState.h"
#include "Graphics.h"
#include "Font.h"
#include "DisplayHelper.h"
#include "NookCharacters.h"

class CharacterScreen : public Screen {
private:
  int selectedCharacter; // 0=NOOK, 1=PIP, 2=BUZZ

  static const int CHARACTER_COUNT = 3;
  const char* characterNames[CHARACTER_COUNT] = {
    "BEAR",
    "BEE",
    "CAT"
  };

  const char* characterSprites[CHARACTER_COUNT] = {
    "(ᵔᴥᵔ)",  // Bear - friendly bear
    "⌒°(❛ᴗ❛)°⌒",  // Bee - happy bee
    "=^._.^="   // Cat - cute cat
  };

  const char* characterDescriptions[CHARACTER_COUNT] = {
    "Jessie · Friendly bear",
    "Buzz · Happy bee",
    "Mittens · Cozy cat"
  };

public:
  CharacterScreen() : selectedCharacter(thermostatState.character) {}

  //===========================================================================
  void onEnter() override {
    Serial.println("=== Character Screen ===");
  }

  //===========================================================================
  void draw() override {
    Serial.println("CharacterScreen: Drawing (VERTICAL 680x920)...");

    // Clear buffer
    Graphics::clearBuffer();

    // Draw outer border
    Graphics::drawRect(20, 20, SCREEN_WIDTH - 40, SCREEN_HEIGHT - 40, true);

    // Header
    Font::drawString(SCREEN_WIDTH / 2 - 70, 50, "CHARACTER", 2, true);

    // Draw 3 character options horizontally
    int startX = 70;
    int spacing = 180;
    int optionY = 160;

    for (int i = 0; i < CHARACTER_COUNT; i++) {
      int itemX = startX + (i * spacing);

      // Draw selection box if selected
      if (i == selectedCharacter) {
        int textWidth = Font::getStringWidth(characterNames[i], 1);
        Graphics::drawRect(itemX - 5, optionY - 5, textWidth + 10, 30, true);
      }

      // Draw character name
      Font::drawString(itemX, optionY, characterNames[i], 1, true);
    }

    // Draw selected character (large preview)
    const unsigned char* characterBitmap = getCharacterBitmap(selectedCharacter, false);
    int charX = SCREEN_WIDTH / 2 - (CHARACTER_WIDTH / 2);
    int charY = 350;
    Graphics::drawBitmap(charX, charY, characterBitmap, CHARACTER_WIDTH, CHARACTER_HEIGHT, true);

    // Draw description of selected character
    int descX = SCREEN_WIDTH / 2 - (Font::getStringWidth(characterDescriptions[selectedCharacter], 1) / 2);
    Font::drawString(descX, 630, characterDescriptions[selectedCharacter], 1, true);

    // Draw current character indicator
    Font::drawString(50, 730, "current:", 1, true);
    Font::drawString(130, 730, characterNames[thermostatState.character], 1, true);

    // Bottom buttons
    int menuY = SCREEN_HEIGHT - 60;
    Font::drawString(50, menuY, "cancel", 1, true);
    Font::drawString(200, menuY, "< prev", 1, true);
    Font::drawString(400, menuY, "next >", 1, true);
    Font::drawString(SCREEN_WIDTH - 80, menuY, "use", 1, true);

    // Send to display
    DisplayHelper::displayBuffer();
    Serial.println("CharacterScreen: Display updated!");
  }

  //===========================================================================
  bool onButtonA(ScreenManager* manager) override {
    // Cancel - go back without saving
    Serial.println("Cancelled - character not changed");
    manager->popScreen();
    return true;
  }

  //===========================================================================
  bool onButtonS(ScreenManager* manager) override {
    // Previous character
    selectedCharacter--;
    if (selectedCharacter < 0) {
      selectedCharacter = CHARACTER_COUNT - 1; // Wrap around
    }

    Serial.print("Previous -> ");
    Serial.println(characterNames[selectedCharacter]);
    return true;
  }

  //===========================================================================
  bool onButtonD(ScreenManager* manager) override {
    // Next character
    selectedCharacter++;
    if (selectedCharacter >= CHARACTER_COUNT) {
      selectedCharacter = 0; // Wrap around
    }

    Serial.print("Next -> ");
    Serial.println(characterNames[selectedCharacter]);
    return true;
  }

  //===========================================================================
  bool onButtonF(ScreenManager* manager) override {
    // Use - save the character change
    Serial.print("Using character: ");
    Serial.println(characterNames[selectedCharacter]);

    // TODO: Actually apply the character change
    thermostatState.character = selectedCharacter;

    Serial.println("Character saved! Returning to menu...");
    manager->popScreen();
    return true;
  }
};

#endif
