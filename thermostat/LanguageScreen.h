//=============================================================================
// Language Screen - Select display language (EN/ES/FR)
//=============================================================================

#ifndef LANGUAGE_SCREEN_H
#define LANGUAGE_SCREEN_H

#include "Screen.h"
#include "ScreenManager.h"
#include "ThermostatState.h"

class LanguageScreen : public Screen {
private:
  int selectedLanguage; // 0=EN, 1=ES, 2=FR

  static const int LANGUAGE_COUNT = 3;
  const char* languageCodes[LANGUAGE_COUNT] = {
    "EN",
    "ES",
    "FR"
  };

  const char* languageNames[LANGUAGE_COUNT] = {
    "English",
    "Español",
    "Français"
  };

  const char* languageDescriptions[LANGUAGE_COUNT] = {
    "Use English for the display.",
    "Usar Español para la pantalla.",
    "Utiliser le Français pour l'affichage."
  };

public:
  LanguageScreen() : selectedLanguage(thermostatState.language) {}

  //===========================================================================
  void onEnter() override {
    Serial.println("=== Language Screen ===");
  }

  //===========================================================================
  void draw() override {
    Serial.println("\n╔═══════════════════════════════════════════════╗");
    Serial.println("║                                               ║");
    Serial.println("║                                               ║");

    // Draw language options horizontally
    Serial.print("║           ");
    for (int i = 0; i < LANGUAGE_COUNT; i++) {
      Serial.print(languageCodes[i]);
      Serial.print("         ");
    }
    Serial.println("    ║");

    Serial.print("║        ");
    for (int i = 0; i < LANGUAGE_COUNT; i++) {
      Serial.print(languageNames[i]);

      // Add spacing based on name length
      int spaces = 11 - strlen(languageNames[i]);
      for (int j = 0; j < spaces; j++) Serial.print(" ");
    }
    Serial.println("║");

    // Draw selection arrow
    Serial.print("║           ");
    for (int i = 0; i < LANGUAGE_COUNT; i++) {
      if (i == selectedLanguage) {
        Serial.print("▲    ");
      } else {
        Serial.print("     ");
      }
      Serial.print("     ");
    }
    Serial.println("   ║");

    Serial.println("║                                               ║");
    Serial.println("║                   (ᵔᴥᵔ)                      ║");
    Serial.println("║                                               ║");

    // Show description of selected language
    Serial.print("║      ");
    Serial.print(languageDescriptions[selectedLanguage]);

    // Add padding
    int padding = 39 - strlen(languageDescriptions[selectedLanguage]);
    for (int i = 0; i < padding; i++) Serial.print(" ");
    Serial.println("║");

    Serial.println("║                                               ║");
    Serial.println("╠═══════════════════════════════════════════════╣");
    Serial.println("║  BACK      < PREV      NEXT >          USE    ║");
    Serial.println("╚═══════════════════════════════════════════════╝");
    Serial.println();
    Serial.print("Selected: ");
    Serial.print(languageNames[selectedLanguage]);
    Serial.print(" (Current: ");
    Serial.print(languageNames[thermostatState.language]);
    Serial.println(")");
    Serial.println("Press: a=BACK  s=PREV  d=NEXT  f=USE");
    Serial.println();
  }

  //===========================================================================
  bool onButtonA(ScreenManager* manager) override {
    // Go back without saving
    Serial.println("Cancelled - language not changed");
    manager->popScreen();
    return true;
  }

  //===========================================================================
  bool onButtonS(ScreenManager* manager) override {
    // Previous language
    selectedLanguage--;
    if (selectedLanguage < 0) {
      selectedLanguage = LANGUAGE_COUNT - 1; // Wrap around
    }

    Serial.print("Previous -> ");
    Serial.println(languageNames[selectedLanguage]);
    return true;
  }

  //===========================================================================
  bool onButtonD(ScreenManager* manager) override {
    // Next language
    selectedLanguage++;
    if (selectedLanguage >= LANGUAGE_COUNT) {
      selectedLanguage = 0; // Wrap around
    }

    Serial.print("Next -> ");
    Serial.println(languageNames[selectedLanguage]);
    return true;
  }

  //===========================================================================
  bool onButtonF(ScreenManager* manager) override {
    // Use - save the language change
    Serial.print("Using language: ");
    Serial.println(languageNames[selectedLanguage]);

    // TODO: Actually apply the language change
    // For now we just save the selection but keep UI in English
    thermostatState.language = selectedLanguage;

    Serial.println("Language saved! Returning to menu...");
    Serial.println("NOTE: Actual translation not implemented yet - UI stays in English");
    manager->popScreen();
    return true;
  }
};

#endif
