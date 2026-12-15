//=============================================================================
// Home Screen - Main thermostat display
//=============================================================================

#ifndef HOME_SCREEN_H
#define HOME_SCREEN_H

#include "Screen.h"
#include "ScreenManager.h"
#include "ThermostatState.h"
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
    Serial.println("\n╔═══════════════════════════════╗");
    Serial.println("║      NOOK THERMOSTAT          ║");
    Serial.println("╠═══════════════════════════════╣");
    Serial.print("║  Mode: ");
    Serial.print(thermostatState.getModeName());
    Serial.println("                     ║");
    Serial.println("║                               ║");
    Serial.print("║  Current Temp:  ");
    Serial.print(thermostatState.currentTemp);
    Serial.println("°C            ║");
    Serial.print("║  Target Temp:   ");
    Serial.print(thermostatState.targetTemp);
    Serial.println("°C            ║");
    Serial.println("║                               ║");
    Serial.print("║  Status: ");
    if (thermostatState.isHeating() || thermostatState.isCooling()) {
      Serial.print(thermostatState.isHeating() ? "Warming up!         " : "Cooling down!       ");
    } else {
      Serial.print("Cozy in here.       ");
    }
    Serial.println("║");
    Serial.println("╠═══════════════════════════════╣");
    Serial.println("║ MENU    -       +        OK   ║");
    Serial.println("╚═══════════════════════════════╝");
    Serial.println();
    Serial.println("Press: a=MENU  s=-  d=+  f=OK");
    Serial.println();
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
