//=============================================================================
// Character Screen - Select display character (NOOK/PIP/BUZZ)
//=============================================================================

#ifndef CHARACTER_SCREEN_H
#define CHARACTER_SCREEN_H

#include "Screen.h"
#include "ScreenManager.h"
#include "ThermostatState.h"

class CharacterScreen : public Screen {
private:
  int selectedCharacter; // 0=NOOK, 1=PIP, 2=BUZZ

  static const int CHARACTER_COUNT = 3;
  const char* characterNames[CHARACTER_COUNT] = {
    "NOOK",
    "PIP",
    "BUZZ"
  };

  const char* characterSprites[CHARACTER_COUNT] = {
    "(ᵔᴥᵔ)",  // Nook - bunny
    "(◕‿◕)",  // Pip - happy face
    "(ಠ_ಠ)"   // Buzz - serious face
  };

  const char* characterDescriptions[CHARACTER_COUNT] = {
    "Nook · Sweater bunny",
    "Pip · Happy helper",
    "Buzz · Cool bee"
  };

public:
  CharacterScreen() : selectedCharacter(thermostatState.character) {}

  //===========================================================================
  void onEnter() override {
    Serial.println("=== Character Screen ===");
  }

  //===========================================================================
  void draw() override {
    Serial.println("\n╔═══════════════════════════════════════════════╗");
    Serial.print("║  CHARACTER");

    // Show page number in top right
    Serial.print("                        ■ 01 / 03   ║");
    Serial.println();

    Serial.println("╠═══════════════════════════════════════════════╣");
    Serial.println("║                                               ║");

    // Draw character options horizontally
    Serial.print("║        ");
    for (int i = 0; i < CHARACTER_COUNT; i++) {
      Serial.print(characterSprites[i]);
      Serial.print("     ");
    }
    Serial.println("        ║");

    Serial.print("║       ");
    for (int i = 0; i < CHARACTER_COUNT; i++) {
      Serial.print(characterNames[i]);

      // Add spacing based on name length
      int spaces = 8 - strlen(characterNames[i]);
      for (int j = 0; j < spaces; j++) Serial.print(" ");
    }
    Serial.println("     ║");

    // Draw selection arrow
    Serial.print("║        ");
    for (int i = 0; i < CHARACTER_COUNT; i++) {
      if (i == selectedCharacter) {
        Serial.print("  ▲   ");
      } else {
        Serial.print("      ");
      }
      Serial.print("  ");
    }
    Serial.println("       ║");

    Serial.println("║                                               ║");

    // Show large preview of selected character
    Serial.println("║                   (ᵔᴥᵔ)                      ║");
    Serial.println("║                                               ║");

    // Show description of selected character
    Serial.print("║           ");
    Serial.print(characterDescriptions[selectedCharacter]);

    // Add padding
    int padding = 34 - strlen(characterDescriptions[selectedCharacter]);
    for (int i = 0; i < padding; i++) Serial.print(" ");
    Serial.println("║");

    Serial.println("║                                               ║");
    Serial.println("╠═══════════════════════════════════════════════╣");
    Serial.println("║  CANCEL    < PREV      NEXT >          USE    ║");
    Serial.println("╚═══════════════════════════════════════════════╝");
    Serial.println();
    Serial.print("Selected: ");
    Serial.print(characterNames[selectedCharacter]);
    Serial.print(" (Current: ");
    Serial.print(characterNames[thermostatState.character]);
    Serial.println(")");
    Serial.println("Press: a=CANCEL  s=PREV  d=NEXT  f=USE");
    Serial.println();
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
