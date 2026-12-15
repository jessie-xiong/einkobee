//=============================================================================
// Thermostat State - Shared state for all screens
//=============================================================================

#ifndef THERMOSTAT_STATE_H
#define THERMOSTAT_STATE_H

#include "Arduino.h"

//=============================================================================
// Global thermostat state
// All screens can read/write to this shared state
//=============================================================================
class ThermostatState {
public:
  // Temperature
  int currentTemp;
  int targetTemp;

  // System mode: 0=HEAT, 1=COOL, 2=OFF
  int systemMode;

  // Character: 0=NOOK, 1=PIP, 2=BUZZ
  int character;

  // Language: 0=EN, 1=ES, 2=FR
  int language;

  // Wiring configuration
  bool wiringG;   // Fan
  bool wiringY1;  // Cool
  bool wiringW2;  // Heating

  // Room name
  String roomName;

  //===========================================================================
  // Constructor - Initialize with defaults
  //===========================================================================
  ThermostatState() {
    currentTemp = 20;
    targetTemp = 20;
    systemMode = 0;  // HEAT
    character = 0;   // NOOK
    language = 0;    // EN
    wiringG = false;
    wiringY1 = false;
    wiringW2 = false;
    roomName = "PET";
  }

  //===========================================================================
  // Check if heating should be active
  //===========================================================================
  bool isHeating() {
    return (systemMode == 0 && targetTemp > currentTemp);
  }

  //===========================================================================
  // Check if cooling should be active
  //===========================================================================
  bool isCooling() {
    return (systemMode == 1 && targetTemp < currentTemp);
  }

  //===========================================================================
  // Get mode name
  //===========================================================================
  const char* getModeName() {
    switch(systemMode) {
      case 0: return "HEAT";
      case 1: return "COOL";
      case 2: return "OFF";
      default: return "UNKNOWN";
    }
  }

  //===========================================================================
  // Get character name
  //===========================================================================
  const char* getCharacterName() {
    switch(character) {
      case 0: return "NOOK";
      case 1: return "PIP";
      case 2: return "BUZZ";
      default: return "UNKNOWN";
    }
  }

  //===========================================================================
  // Get language code
  //===========================================================================
  const char* getLanguageCode() {
    switch(language) {
      case 0: return "EN";
      case 1: return "ES";
      case 2: return "FR";
      default: return "EN";
    }
  }

  //===========================================================================
  // Print current state (for debugging)
  //===========================================================================
  void printState() {
    Serial.println("\n=== THERMOSTAT STATE ===");
    Serial.print("Current Temp: "); Serial.print(currentTemp); Serial.println("°C");
    Serial.print("Target Temp:  "); Serial.print(targetTemp); Serial.println("°C");
    Serial.print("Mode:         "); Serial.println(getModeName());
    Serial.print("Character:    "); Serial.println(getCharacterName());
    Serial.print("Language:     "); Serial.println(getLanguageCode());
    Serial.print("Room:         "); Serial.println(roomName);
    Serial.println("Wiring:");
    Serial.print("  G (Fan):    "); Serial.println(wiringG ? "SELECTED" : "NOT SELECTED");
    Serial.print("  Y1 (Cool):  "); Serial.println(wiringY1 ? "SELECTED" : "NOT SELECTED");
    Serial.print("  W2 (Heat):  "); Serial.println(wiringW2 ? "SELECTED" : "NOT SELECTED");
    Serial.println("========================\n");
  }
};

// Global instance - accessible from all screens
extern ThermostatState thermostatState;

#endif
