//=============================================================================
// Language Screen - Select display language (EN/ES/FR)
//=============================================================================

#ifndef LANGUAGE_SCREEN_H
#define LANGUAGE_SCREEN_H

#include "Screen.h"
#include "ScreenManager.h"
#include "ThermostatState.h"
#include "Graphics.h"
#include "Font.h"
#include "DisplayHelper.h"
#include "NookCharacters.h"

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
    "Espanol",
    "Francais"
  };

  const char* languageDescriptions[LANGUAGE_COUNT] = {
    "Use English for the display.",
    "Usar Espanol para la pantalla.",
    "Utiliser le Francais pour l'affichage."
  };

public:
  LanguageScreen() : selectedLanguage(thermostatState.language) {}

  //===========================================================================
  void onEnter() override {
    Serial.println("=== Language Screen ===");
  }

  //===========================================================================
  void draw() override {
    Serial.println("LanguageScreen: Drawing (VERTICAL 680x920)...");

    // Clear buffer
    Graphics::clearBuffer();

    // Draw outer border

    // Center the header
    int headerWidth = Font::getStringWidth("LANGUAGE", 2);
    int headerX = (SCREEN_WIDTH - headerWidth) / 2;
    Font::drawString(headerX, 50, "LANGUAGE", 2, true);

    // Draw 3 language options horizontally
    int startX = 100;
    int spacing = 180;
    int optionY = 160;

    for (int i = 0; i < LANGUAGE_COUNT; i++) {
      int itemX = startX + (i * spacing);

      // Draw selection box if selected
      if (i == selectedLanguage) {
        int textWidth = Font::getStringWidth(languageCodes[i], 1);
        Graphics::drawRoundRect(itemX - 15, optionY - 33, textWidth + 30, 45, 10, true);
      }

      // Draw language code
      Font::drawString(itemX, optionY, languageCodes[i], 1, true);
    }

    // Draw current character
    const unsigned char* characterBitmap = getCharacterBitmap(thermostatState.character, false);
    int charX = SCREEN_WIDTH / 2 - (CHARACTER_WIDTH / 2);
    int charY = 350;
    Graphics::drawBitmap(charX, charY, characterBitmap, CHARACTER_WIDTH, CHARACTER_HEIGHT, true);

    // Draw description of selected language
    int descX = SCREEN_WIDTH / 2 - (Font::getStringWidth(languageDescriptions[selectedLanguage], 1) / 2);
    Font::drawString(descX, 630, languageDescriptions[selectedLanguage], 1, true);

    // Draw current language indicator centered
    int currentLabelWidth = Font::getStringWidth("current:", 1);
    int currentValueWidth = Font::getStringWidth(languageNames[thermostatState.language], 1);
    int totalWidth = currentLabelWidth + 10 + currentValueWidth;
    int currentStartX = (SCREEN_WIDTH - totalWidth) / 2;
    Font::drawString(currentStartX, 730, "current:", 1, true);
    Font::drawString(currentStartX + currentLabelWidth + 10, 730, languageNames[thermostatState.language], 1, true);
    // Bottom buttons
    int menuY = SCREEN_HEIGHT - 60;
    Font::drawString(50, menuY, "back", 1, true);
    Font::drawString(200, menuY, "< prev", 1, true);
    Font::drawString(400, menuY, "next >", 1, true);
    Font::drawString(SCREEN_WIDTH - 100, menuY, "use", 1, true);

    // Send to display
    DisplayHelper::displayBuffer();
    Serial.println("LanguageScreen: Display updated!");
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
