//=============================================================================
// Button Handler - Routes button presses to current screen
//=============================================================================

#ifndef BUTTON_HANDLER_H
#define BUTTON_HANDLER_H

#include "ScreenManager.h"

class ButtonHandler {
public:
  //===========================================================================
  // Handle button press
  // button: 'a', 's', 'd', or 'f'
  //===========================================================================
  void handleButton(char button, ScreenManager* manager) {
    Screen* currentScreen = manager->getCurrentScreen();
    if (!currentScreen) {
      Serial.println("No screen to handle button");
      return;
    }

    bool handled = false;

    switch(button) {
      case 'a': // Left/Back
        handled = currentScreen->onButtonA(manager);
        if (!handled) {
          // Default behavior: go back
          if (manager->getStackSize() > 1) {
            manager->popScreen();
          } else {
            Serial.println("Already at root screen");
          }
        }
        break;

      case 's': // Down/Prev
        handled = currentScreen->onButtonS(manager);
        break;

      case 'd': // Up/Next
        handled = currentScreen->onButtonD(manager);
        break;

      case 'f': // Right/OK
        handled = currentScreen->onButtonF(manager);
        break;

      default:
        Serial.print("Unknown button: ");
        Serial.println(button);
        return;
    }

    // Request redraw after button press
    manager->requestRedraw();
  }
};

#endif
