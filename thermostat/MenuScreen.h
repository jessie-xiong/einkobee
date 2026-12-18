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
#include "NookCharacters.h"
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

  //===========================================================================
  // Draw icon above menu item (Tamagotchi style!)
  //===========================================================================
  void drawMenuIcon(int x, int y, int iconType) {
    int iconSize = 40;
    int cx = x + 45;  // Center of icon area
    int cy = y - 60;  // Above the text

    switch(iconType) {
      case 0: // MODE - Sun/Thermometer (thicker lines)
        Graphics::drawCircle(cx, cy, 15, true);
        Graphics::drawCircle(cx, cy, 14, true);  // Double for thickness
        // Sun rays (thicker - draw twice)
        Graphics::drawLine(cx, cy - 20, cx, cy - 25, true);
        Graphics::drawLine(cx + 1, cy - 20, cx + 1, cy - 25, true);
        Graphics::drawLine(cx, cy + 20, cx, cy + 25, true);
        Graphics::drawLine(cx + 1, cy + 20, cx + 1, cy + 25, true);
        Graphics::drawLine(cx - 20, cy, cx - 25, cy, true);
        Graphics::drawLine(cx - 20, cy + 1, cx - 25, cy + 1, true);
        Graphics::drawLine(cx + 20, cy, cx + 25, cy, true);
        Graphics::drawLine(cx + 20, cy + 1, cx + 25, cy + 1, true);
        break;

      case 1: // PHONE - Phone icon (thicker)
        Graphics::drawRect(cx - 12, cy - 18, 24, 36, true);
        Graphics::drawRect(cx - 11, cy - 17, 22, 34, true);  // Inner for thickness
        Graphics::fillCircle(cx, cy + 12, 3, true);
        Graphics::drawHLine(cx - 8, cy - 14, 16, true);
        Graphics::drawHLine(cx - 8, cy - 13, 16, true);  // Thicker
        break;

      case 2: // WIRING - Plug icon (thicker)
        Graphics::drawRect(cx - 15, cy - 10, 30, 20, true);
        Graphics::drawRect(cx - 14, cy - 9, 28, 18, true);  // Inner for thickness
        // Prongs (thicker)
        Graphics::fillRect(cx - 9, cy - 20, 3, 10, true);
        Graphics::fillRect(cx + 6, cy - 20, 3, 10, true);
        // Wire (thicker)
        Graphics::fillRect(cx - 4, cy + 15, 8, 2, true);
        break;

      case 3: // CHARACTER - Smiley face (thicker)
        Graphics::drawCircle(cx, cy, 18, true);
        Graphics::drawCircle(cx, cy, 17, true);  // Double for thickness
        Graphics::fillCircle(cx - 8, cy - 5, 3, true);  // Eyes
        Graphics::fillCircle(cx + 8, cy - 5, 3, true);
        Graphics::drawCircle(cx, cy + 2, 10, true);     // Smile
        Graphics::drawCircle(cx, cy + 2, 9, true);      // Thicker
        Graphics::drawHLine(cx - 10, cy + 2, 20, false); // Erase top
        Graphics::drawHLine(cx - 10, cy + 1, 20, false);
        break;

      case 4: // LANGUAGE - "Aa" text
        Font::drawString(cx - 15, cy, "Aa", 1, true);
        break;
    }
  }

public:
  MenuScreen() : selectedIndex(0) {}

  //===========================================================================
  void onEnter() override {
    Serial.println("=== Menu Screen ===");
    selectedIndex = 0;
  }

  //===========================================================================
  void draw() override {
    Serial.println("MenuScreen: Drawing (VERTICAL 680x920)...");

    // Clear buffer
    Graphics::clearBuffer();
    
    // Draw header: "e-inkobee" centered
    int headerX = SCREEN_WIDTH / 2 - 50;
    Font::drawString(headerX - 80, 70, "e-inkobee", 2, true);

    Font::drawString(SCREEN_WIDTH - 120, 50, "jb's", 1, true);
    Font::drawString(SCREEN_WIDTH - 120, 80, "house", 1, true);

    // Draw FIRST 3 menu items HORIZONTALLY above bear
    int topRowY = 180;
    int topSpacing = 180;
    int topStartX = 100;

    for (int i = 0; i < 3; i++) {
      int itemX = topStartX + (i * topSpacing);
      int itemY = topRowY;

      // Draw icon above text
      drawMenuIcon(itemX, itemY, i);

      // Draw item name
      if (i == selectedIndex) {
        // Selected item - draw box around it
        int textWidth = Font::getStringWidth(menuItems[i], 1);
        Graphics::drawRoundRect(itemX - 15, itemY - 33, textWidth + 30, 45, 10, true);
        Font::drawString(itemX, itemY, menuItems[i], 1, true);
      } else {
        Font::drawString(itemX, itemY, menuItems[i], 1, true);
      }
    }

    // Draw current character
    const unsigned char* characterBitmap = getCharacterBitmap(thermostatState.character, false);
    int charX = SCREEN_WIDTH / 2 - (CHARACTER_WIDTH / 2);
    int charY = 350;
    Graphics::drawBitmap(charX, charY, characterBitmap, CHARACTER_WIDTH, CHARACTER_HEIGHT, true);

    // Draw LAST 2 menu items HORIZONTALLY below bear
    int bottomRowY = 800;
    int bottomSpacing = 240;
    int bottomStartX = 140;

    for (int i = 3; i < MENU_COUNT; i++) {
      int itemX = bottomStartX + ((i - 3) * bottomSpacing);
      int itemY = bottomRowY;

      // Draw icon above text
      drawMenuIcon(itemX, itemY, i);

      // Draw item name
      if (i == selectedIndex) {
        // Selected item - draw box around it
        int textWidth = Font::getStringWidth(menuItems[i], 1);
        Graphics::drawRoundRect(itemX - 15, itemY - 33, textWidth + 30, 45, 10, true);
        Font::drawString(itemX, itemY, menuItems[i], 1, true);
      } else {
        Font::drawString(itemX, itemY, menuItems[i], 1, true);
      }
    }

    // Draw "current" label centered
    int currentLabelWidth = Font::getStringWidth("current:", 1);
    int currentValueWidth = Font::getStringWidth(menuItems[selectedIndex], 1);
    int totalWidth = currentLabelWidth + 10 + currentValueWidth;
    int currentStartX = (SCREEN_WIDTH - totalWidth) / 2;
    Font::drawString(currentStartX, 630, "current:", 1, true);
    Font::drawString(currentStartX + currentLabelWidth + 10, 630, menuItems[selectedIndex], 1, true);

    // Bottom buttons (HORIZONTAL layout)
    int menuY = SCREEN_HEIGHT - 60;
    Font::drawString(50, menuY, "home", 1, true);
    Font::drawString(200, menuY, "< prev", 1, true);
    Font::drawString(400, menuY, "next >", 1, true);
    Font::drawString(SCREEN_WIDTH - 90, menuY, "open", 1, true);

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
