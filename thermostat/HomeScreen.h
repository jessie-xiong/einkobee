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
#include "NookBear.h"
#include "NookBearWarm.h"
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

    // Draw outer border (20px margin)
    Graphics::drawRect(20, 20, SCREEN_WIDTH - 40, SCREEN_HEIGHT - 40, true);

    // Draw header: "e-inkobee" centered
    int headerX = SCREEN_WIDTH / 2 - 70;
    Font::drawString(headerX, 50, "e-inkobee", 2, true);

    // Draw room name centered below
    Font::drawString(SCREEN_WIDTH / 2 - 50, 90, "jb's house", 1, true);

    // Draw mode indicator (top right)
    Font::drawString(SCREEN_WIDTH - 80, 50, thermostatState.getModeName(), 1, true);
    Graphics::fillRect(SCREEN_WIDTH - 95, 53, 8, 8, true);

    // Draw TARGET temp (centered, below header)
    int targetX = SCREEN_WIDTH / 2 - 50;
    Font::drawString(targetX, 140, "target", 1, true);
    Font::drawInt(targetX + 10, 170, thermostatState.targetTemp, 2, true);
    Font::drawString(targetX + 65, 170, "C", 2, true);

    // Draw CURRENT temp (LARGE, centered)
    int tempX = SCREEN_WIDTH / 2 - 70;
    int tempY = 300;
    Font::drawInt(tempX, tempY, thermostatState.currentTemp, 3, true);
    Font::drawString(tempX + 100, tempY + 15, "C", 2, true);

    // Draw "room temp" label
    Font::drawString(tempX - 10, tempY + 90, "room temp", 2, true);

    // Draw Nook bear character (warm bear when heating)
    int charX = SCREEN_WIDTH / 2 - (NOOK_BEAR_WIDTH / 2);
    int charY = 500;
    if (thermostatState.isHeating()) {
      Graphics::drawBitmap(charX, charY, epd_bitmap_warmbear, NOOK_BEAR_WIDTH, NOOK_BEAR_HEIGHT, true, true);
    } else {
      Graphics::drawBitmap(charX, charY, epd_bitmap_bear, NOOK_BEAR_WIDTH, NOOK_BEAR_HEIGHT, true, true);
    }

    // Draw status message
    const char* status;
    if (thermostatState.isHeating()) {
      status = "warming up!";
    } else if (thermostatState.isCooling()) {
      status = "cooling down!";
    } else {
      status = "cozy in here.";
    }
    int statusX = SCREEN_WIDTH / 2 - (Font::getStringWidth(status, 1) / 2);
    Font::drawString(statusX, 750, status, 1, true);

    // Draw bottom menu bar (HORIZONTAL layout)
    int menuY = SCREEN_HEIGHT - 60;
    Font::drawString(60, menuY, "menu", 1, true);
    Font::drawString(230, menuY, "-", 2, true);
    Font::drawString(380, menuY, "+", 2, true);
    Font::drawString(SCREEN_WIDTH - 80, menuY, "ok", 1, true);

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
