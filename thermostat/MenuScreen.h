//=============================================================================
// Menu Screen - Main settings menu with 6 options
//=============================================================================

#ifndef MENU_SCREEN_H
#define MENU_SCREEN_H

#include "Screen.h"
#include "ScreenManager.h"
#include "ModeScreen.h"
#include "WiringScreen.h"
#include "CharacterScreen.h"
#include "LanguageScreen.h"

class MenuScreen : public Screen {
private:
  int selectedIndex;

  // Menu items
  static const int MENU_COUNT = 5;
  const char* menuItems[MENU_COUNT] = {
    "MODE",
    "PHONE",
    "WIRING",
    "CHARACTER",
    "LANGUAGE"
  };

public:
  MenuScreen() : selectedIndex(0) {}

  //===========================================================================
  void onEnter() override {
    Serial.println("=== Menu Screen ===");
    selectedIndex = 0;
  }

  //===========================================================================
  void draw() override {
    Serial.println("\n╔═══════════════════════════════════════════════╗");
    Serial.println("║           NOOK THERMOSTAT - MENU              ║");
    Serial.println("╠═══════════════════════════════════════════════╣");
    Serial.println("║                                               ║");

    // Draw all menu items with selection indicator
    Serial.print("║  ");
    for (int i = 0; i < MENU_COUNT; i++) {
      if (i == selectedIndex) {
        Serial.print("[");
        Serial.print(menuItems[i]);
        Serial.print("]");
      } else {
        Serial.print(" ");
        Serial.print(menuItems[i]);
        Serial.print(" ");
      }
      Serial.print("  ");
    }
    Serial.println("║");

    // Draw selection arrow
    Serial.print("║  ");
    for (int i = 0; i < MENU_COUNT; i++) {
      int itemLen = strlen(menuItems[i]);
      if (i == selectedIndex) {
        // Center arrow under selected item
        int spaces = (itemLen + 2) / 2;
        for (int j = 0; j < spaces; j++) Serial.print(" ");
        Serial.print("▲");
        for (int j = spaces; j < itemLen + 1; j++) Serial.print(" ");
      } else {
        // Spaces for non-selected items
        for (int j = 0; j < itemLen + 2; j++) Serial.print(" ");
      }
      Serial.print("  ");
    }
    Serial.println("║");

    Serial.println("║                                               ║");
    Serial.println("║                   (ᵔᴥᵔ)                      ║");
    Serial.println("║                   Nook                        ║");
    Serial.println("║                                               ║");
    Serial.print("║           Current: ");
    Serial.print(menuItems[selectedIndex]);

    // Add padding to align properly
    int padding = 27 - strlen(menuItems[selectedIndex]);
    for (int i = 0; i < padding; i++) Serial.print(" ");
    Serial.println("║");

    Serial.println("║                                               ║");
    Serial.println("╠═══════════════════════════════════════════════╣");
    Serial.println("║  BACK      < PREV      NEXT >         OPEN    ║");
    Serial.println("╚═══════════════════════════════════════════════╝");
    Serial.println();
    Serial.print("Selected: ");
    Serial.println(menuItems[selectedIndex]);
    Serial.println("Press: a=BACK  s=PREV  d=NEXT  f=OPEN");
    Serial.println();
  }

  //===========================================================================
  bool onButtonA(ScreenManager* manager) override {
    // Go back to home screen
    Serial.println("Going back to home...");
    manager->popScreen();
    return true;
  }

  //===========================================================================
  bool onButtonS(ScreenManager* manager) override {
    // Previous menu item
    selectedIndex--;
    if (selectedIndex < 0) {
      selectedIndex = MENU_COUNT - 1; // Wrap around
    }

    Serial.print("Previous -> ");
    Serial.println(menuItems[selectedIndex]);
    return true;
  }

  //===========================================================================
  bool onButtonD(ScreenManager* manager) override {
    // Next menu item
    selectedIndex++;
    if (selectedIndex >= MENU_COUNT) {
      selectedIndex = 0; // Wrap around
    }

    Serial.print("Next -> ");
    Serial.println(menuItems[selectedIndex]);
    return true;
  }

  //===========================================================================
  bool onButtonF(ScreenManager* manager) override {
    // Open selected menu item
    Serial.print("Opening: ");
    Serial.println(menuItems[selectedIndex]);

    // Push appropriate screen based on selection
    switch(selectedIndex) {
      case 0: // MODE
        Serial.println(">>> Opening MODE screen");
        manager->pushScreen(new ModeScreen());
        break;
      case 1: // PHONE
        Serial.println(">>> PHONE screen not implemented yet (QR Code pairing)");
        break;
      case 2: // WIRING
        Serial.println(">>> Opening WIRING screen");
        manager->pushScreen(new WiringScreen());
        break;
      case 3: // CHARACTER
        Serial.println(">>> Opening CHARACTER screen");
        manager->pushScreen(new CharacterScreen());
        break;
      case 4: // LANGUAGE
        Serial.println(">>> Opening LANGUAGE screen");
        manager->pushScreen(new LanguageScreen());
        break;
    }

    return true;
  }
};

#endif
