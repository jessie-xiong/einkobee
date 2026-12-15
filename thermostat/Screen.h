//=============================================================================
// Screen Base Class - Interface for all screens
//=============================================================================

#ifndef SCREEN_H
#define SCREEN_H

#include "Arduino.h"

class ScreenManager; // Forward declaration

//=============================================================================
// Base Screen Class
// All screens inherit from this and implement the virtual methods
//=============================================================================
class Screen {
public:
  virtual ~Screen() {}

  // Called when screen is first pushed onto stack
  virtual void onEnter() {
    Serial.println("Screen::onEnter()");
  }

  // Called when screen is popped from stack
  virtual void onExit() {
    Serial.println("Screen::onExit()");
  }

  // Called when returning to this screen from a child screen
  virtual void onResume() {
    Serial.println("Screen::onResume()");
  }

  // Called every frame to draw the screen
  virtual void draw() {
    Serial.println("Screen::draw() - Override this!");
  }

  // Called every loop iteration for updates/animations
  virtual void update() {
    // Optional - override if needed
  }

  // Button handlers - return true if handled, false to pass to parent
  virtual bool onButtonA(ScreenManager* manager) { return false; } // Left/Back
  virtual bool onButtonS(ScreenManager* manager) { return false; } // Down/Prev
  virtual bool onButtonD(ScreenManager* manager) { return false; } // Up/Next
  virtual bool onButtonF(ScreenManager* manager) { return false; } // Right/OK
};

#endif
