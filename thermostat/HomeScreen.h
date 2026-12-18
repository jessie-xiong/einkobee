//=============================================================================
// Home Screen - Main thermostat display
//=============================================================================

#ifndef HOME_SCREEN_H
#define HOME_SCREEN_H

#include "Screen.h"
#include "ScreenManager.h"
#include "ThermostatState.h"
#include "Graphics.h"
#include "Font.h"
#include "DisplayHelper.h"
#include "NookCharacters.h"
#include "MenuScreen.h"

class HomeScreen : public Screen {
public:
  HomeScreen() {}

  //===========================================================================
  void onEnter() override {
    Serial.println("=== Home Screen ===");
  }

  //===========================================================================
  void draw() override {
    Serial.println("HomeScreen: Drawing UI (VERTICAL 680x920)...");

    // Clear buffer
    Graphics::clearBuffer();

    // Draw header: "e-inkobee" centered
    int headerX = SCREEN_WIDTH / 2 - 50;
    Font::drawString(headerX - 80, 70, "e-inkobee", 2, true);

    Font::drawString(50, 50, thermostatState.getModeName(), 1, true);

    Font::drawString(SCREEN_WIDTH - 120, 50, "jb's", 1, true);
    Font::drawString(SCREEN_WIDTH - 120, 80, "house", 1, true);



    int targetX = SCREEN_WIDTH / 2 - 50;

    // Clear area behind target temp to erase old digits
    Graphics::fillRect(targetX - 160, 100, 450, 100, false);  // Black outline rectangle

    // Draw unfilled rounded rectangle outline around target temp
    Graphics::drawRoundRect(targetX - 160, 100, 450, 100, 10, true);  // Black outline with rounded corners

    Font::drawInt(targetX + 15, 170, thermostatState.targetTemp, 2, true);
    Font::drawString(targetX + 110, 170, "C", 1, true);
    Font::drawString(targetX - 100, 160, "target", 1, true);

    // Draw CURRENT temp (LARGE, centered)
    int tempX = SCREEN_WIDTH / 2 - 70;
    int tempY = 300;

    // Clear area behind current temp to erase old digits
    Graphics::fillRect(tempX - 10, tempY - 10, 120, 70, false);  // White rectangle
    Font::drawInt(tempX, tempY, thermostatState.currentTemp, 3, true);
    Font::drawString(tempX + 150, tempY, "C", 2, true);

    // Draw "room temp" label
    Font::drawString(tempX, tempY + 60, "room temp", 1, true);

    // Draw character (switches to warm variant when heating)
    int charX = SCREEN_WIDTH / 2 - (CHARACTER_WIDTH / 2);
    int charY = 440;  // Lowered by 20 pixels

    // Clear character area first to prevent ghosting when switching
    Graphics::fillRect(charX, charY, CHARACTER_WIDTH, CHARACTER_HEIGHT, true);

    // Use warm variant when actively heating
    bool useWarmVariant = isWarmMode(thermostatState.isHeating());

    // Get the correct character bitmap based on selected character and warm state
    const unsigned char* characterBitmap = getCharacterBitmap(thermostatState.character, useWarmVariant);

    // Draw the character
    Graphics::drawBitmap(charX, charY, characterBitmap, CHARACTER_WIDTH, CHARACTER_HEIGHT, true, true);

    // Draw status message (moved up to stay with bear)
    const char* status;
    if (thermostatState.isHeating()) {
      status = "warming up!";
    } else if (thermostatState.isCooling()) {
      status = "cooling down!";
    } else {
      status = "stay cozy ";
    }
    int statusX = SCREEN_WIDTH / 2 - (Font::getStringWidth(status, 1) / 2);
    Font::drawString(statusX, 690, status, 1, true);  // Lowered by 20 pixels

    // Draw bottom menu bar (HORIZONTAL layout)
    int menuY = SCREEN_HEIGHT - 60;
    Font::drawString(60, menuY, "menu", 1, true);
    Font::drawString(230, menuY, "-", 2, true);
    Font::drawString(380, menuY, "+", 2, true);
//    Font::drawString(SCREEN_WIDTH - 80, menuY, "ok", 1, true);

    // Send to display
    Serial.println("HomeScreen: Display updated!");
    DisplayHelper::displayBuffer();
  }

  //===========================================================================
  bool onButtonA(ScreenManager* manager) override {
    Serial.println("Opening MENU...");
    manager->pushScreen(new MenuScreen());
    return true; // Handled
  }

  //===========================================================================
  bool onButtonS(ScreenManager* manager) override {
    // Decrease target temp
    thermostatState.targetTemp--;
    if (thermostatState.targetTemp < 10) thermostatState.targetTemp = 10;

    Serial.print("Target decreased to: ");
    Serial.println(thermostatState.targetTemp);

    return true;
  }

  //===========================================================================
  bool onButtonD(ScreenManager* manager) override {
    // Increase target temp
    thermostatState.targetTemp++;
    if (thermostatState.targetTemp > 30) thermostatState.targetTemp = 30;

    Serial.print("Target increased to: ");
    Serial.println(thermostatState.targetTemp);

    return true;
  }

  //===========================================================================
  bool onButtonF(ScreenManager* manager) override {
    Serial.println("OK pressed - Opening target adjustment (not implemented yet)");
    // TODO: Push set target screen
    return true;
  }
};

#endif
