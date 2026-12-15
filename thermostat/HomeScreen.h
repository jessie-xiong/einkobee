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
    Serial.println("HomeScreen: Drawing UI to display...");

    // Clear buffer
    Graphics::clearBuffer();

    // Draw outer border (20px margin)
    Graphics::drawRect(20, 20, SCREEN_WIDTH - 40, SCREEN_HEIGHT - 40, true);

    // Draw inner content area border
    Graphics::drawRect(40, 80, SCREEN_WIDTH - 80, SCREEN_HEIGHT - 160, true);

    // Draw header: "nook." on left
    Font::drawString(50, 50, "nook.", 1, true);

    // Draw room name top right
    Font::drawString(SCREEN_WIDTH - 220, 50, "room pet / n01", 1, true);

    // Draw mode indicator (top right of content area)
    Font::drawString(SCREEN_WIDTH - 150, 110, thermostatState.getModeName(), 1, true);
    Graphics::fillRect(SCREEN_WIDTH - 165, 113, 8, 8, true); // Square indicator

    // Draw TARGET temp (small, top left of content)
    Font::drawString(80, 150, "target", 1, true);
    Font::drawInt(80, 180, thermostatState.targetTemp, 1, true);
    Font::drawString(110, 180, "C", 1, true);

    // Draw CURRENT temp (LARGE, center)
    int tempX = SCREEN_WIDTH / 2 - 50;
    int tempY = 280;
    Font::drawInt(tempX, tempY, thermostatState.currentTemp, 3, true);
    Font::drawString(tempX + 70, tempY + 10, "C", 2, true);

    // Draw "room temp" label below
    Font::drawString(tempX - 20, tempY + 60, "room temp", 1, true);

    // Draw Nook character (placeholder - simple smiley for now)
    int charX = SCREEN_WIDTH / 2 - 50;
    int charY = 420;
    Graphics::drawCircle(charX, charY, 40, true);       // Head
    Graphics::fillCircle(charX - 15, charY - 10, 5, true);  // Left eye
    Graphics::fillCircle(charX + 15, charY - 10, 5, true);  // Right eye
    Graphics::drawCircle(charX, charY + 5, 20, true);   // Smile
    Graphics::drawHLine(charX - 20, charY + 5, 40, false); // Erase top of smile circle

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
    Font::drawString(statusX, 520, status, 1, true);

    // Draw bottom menu bar
    int menuY = SCREEN_HEIGHT - 90;
    Font::drawString(60, menuY, "menu", 1, true);
    Font::drawString(300, menuY, "-", 2, true);
    Font::drawString(500, menuY, "+", 2, true);
    Font::drawString(SCREEN_WIDTH - 120, menuY, "ok", 1, true);

    // Send to display
    Serial.println("HomeScreen: Sending to display...");
    DisplayHelper::displayBuffer();
    Serial.println("HomeScreen: Display updated!");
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
