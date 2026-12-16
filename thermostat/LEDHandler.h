#ifndef LED_HANDLER_H
#define LED_HANDLER_H

#include "Arduino.h"
#include "ThermostatState.h"

class LEDHandler {
private:
  int heatingLED;
  int coolingLED;
  int statusLED;

public:
  LEDHandler(int heatPin, int coolPin, int statusPin) {
    heatingLED = heatPin;
    coolingLED = coolPin;
    statusLED = statusPin;

    // Setup pins
    pinMode(heatingLED, OUTPUT);
    pinMode(coolingLED, OUTPUT);
    pinMode(statusLED, OUTPUT);

    // Turn all off
    digitalWrite(heatingLED, LOW);
    digitalWrite(coolingLED, LOW);
    digitalWrite(statusLED, LOW);

    Serial.println("LEDHandler: Initialized");
  }

  void update(ThermostatState& state) {
    // Heating LED
    if (state.isHeating()) {
      digitalWrite(heatingLED, HIGH);  // Turn on when heating
    } else {
      digitalWrite(heatingLED, LOW);
    }

    // Cooling LED
    if (state.isCooling()) {
      digitalWrite(coolingLED, HIGH);  // Turn on when cooling
    } else {
      digitalWrite(coolingLED, LOW);
    }

    // Status LED (blink when system is active)
    if (state.isHeating() || state.isCooling()) {
      // Blink status LED
      static unsigned long lastBlink = 0;
      static bool statusState = false;

      if (millis() - lastBlink > 500) {  // Blink every 500ms
        statusState = !statusState;
        digitalWrite(statusLED, statusState ? HIGH : LOW);
        lastBlink = millis();
      }
    } else {
      // Solid on when idle
      digitalWrite(statusLED, HIGH);
    }
  }
};

#endif
