//=============================================================================
// Menu Screen - Main settings menu with 6 options
//=============================================================================

#ifndef MENU_SCREEN_H
#define MENU_SCREEN_H

#include "Screen.h"
#include "ScreenManager.h"
#include "Graphics.h"
#include "Font.h"
#include "DisplayHelper.h"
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
    "mode",
    "phone",
    "wiring",
    "character",
    "language"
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
    Serial.println("MenuScreen: Drawing to display...");

    // Clear buffer
    Graphics::clearBuffer();

    // Draw outer border
    Graphics::drawRect(20, 20, SCREEN_WIDTH - 40, SCREEN_HEIGHT - 40, true);

    // Header
    Font::drawString(50, 50, "nook.", 1, true);
    Font::drawString(SCREEN_WIDTH - 220, 50, "room pet / n01", 1, true);

    // Draw inner content border
    Graphics::drawRect(40, 80, SCREEN_WIDTH - 80, SCREEN_HEIGHT - 160, true);

    // Draw menu items horizontally
    int startX = 70;
    int itemY = 150;
    int spacing = 110;

    for (int i = 0; i < MENU_COUNT; i++) {
      int itemX = startX + (i * spacing);

      // Draw item name
      if (i == selectedIndex) {
        // Selected item - draw box around it
        int textWidth = Font::getStringWidth(menuItems[i], 1);
        Graphics::drawRect(itemX - 5, itemY - 5, textWidth + 10, 30, true);
        Font::drawString(itemX, itemY, menuItems[i], 1, true);
      } else {
        Font::drawString(itemX, itemY, menuItems[i], 1, true);
      }
    }

    // Draw Nook character
    int charX = SCREEN_WIDTH / 2;
    int charY = 350;
    Graphics::drawCircle(charX, charY, 40, true);
    Graphics::fillCircle(charX - 15, charY - 10, 5, true);
    Graphics::fillCircle(charX + 15, charY - 10, 5, true);
    Graphics::drawCircle(charX, charY + 5, 20, true);
    Graphics::drawHLine(charX - 20, charY + 5, 40, false);

    // Draw "current" label
    Font::drawString(SCREEN_WIDTH / 2 - 50, 450, "current:", 1, true);
    Font::drawString(SCREEN_WIDTH / 2 - 50, 480, menuItems[selectedIndex], 1, true);

    // Bottom buttons
    int menuY = SCREEN_HEIGHT - 90;
    Font::drawString(60, menuY, "back", 1, true);
    Font::drawString(280, menuY, "< prev", 1, true);
    Font::drawString(520, menuY, "next >", 1, true);
    Font::drawString(SCREEN_WIDTH - 120, menuY, "open", 1, true);

    // Send to display
    DisplayHelper::displayBuffer();
    Serial.println("MenuScreen: Display updated!");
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
