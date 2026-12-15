//=============================================================================
// Screen Manager - Handles screen stack and transitions
//=============================================================================

#ifndef SCREEN_MANAGER_H
#define SCREEN_MANAGER_H

#include "Screen.h"

#define MAX_SCREEN_STACK 5

class ScreenManager {
private:
  Screen* screenStack[MAX_SCREEN_STACK];
  int stackSize;
  bool needsRedraw;

public:
  ScreenManager() : stackSize(0), needsRedraw(true) {}

  //===========================================================================
  // Initialize screen manager
  //===========================================================================
  void init() {
    stackSize = 0;
    needsRedraw = true;
    Serial.println("ScreenManager initialized");
  }

  //===========================================================================
  // Push a new screen onto the stack
  //===========================================================================
  void pushScreen(Screen* screen) {
    if (stackSize >= MAX_SCREEN_STACK) {
      Serial.println("ERROR: Screen stack full!");
      return;
    }

    screenStack[stackSize++] = screen;
    screen->onEnter();
    needsRedraw = true;

    Serial.print("Pushed screen. Stack size: ");
    Serial.println(stackSize);
  }

  //===========================================================================
  // Pop the current screen and return to previous
  //===========================================================================
  void popScreen() {
    if (stackSize <= 1) {
      Serial.println("Cannot pop - only one screen on stack");
      return;
    }

    Screen* oldScreen = screenStack[--stackSize];
    oldScreen->onExit();
    delete oldScreen;

    Screen* currentScreen = getCurrentScreen();
    if (currentScreen) {
      currentScreen->onResume();
    }

    needsRedraw = true;

    Serial.print("Popped screen. Stack size: ");
    Serial.println(stackSize);
  }

  //===========================================================================
  // Replace current screen with a new one
  //===========================================================================
  void replaceScreen(Screen* screen) {
    if (stackSize == 0) {
      pushScreen(screen);
      return;
    }

    Screen* oldScreen = screenStack[stackSize - 1];
    oldScreen->onExit();
    delete oldScreen;

    screenStack[stackSize - 1] = screen;
    screen->onEnter();
    needsRedraw = true;

    Serial.println("Replaced current screen");
  }

  //===========================================================================
  // Get current (top) screen
  //===========================================================================
  Screen* getCurrentScreen() {
    if (stackSize == 0) return nullptr;
    return screenStack[stackSize - 1];
  }

  //===========================================================================
  // Update current screen
  //===========================================================================
  void update() {
    Screen* current = getCurrentScreen();
    if (current && needsRedraw) {
      Serial.println("--- Screen redraw requested ---");
      current->draw();
      needsRedraw = false;
      Serial.println("--- Screen redraw complete ---");
    }

    if (current) {
      current->update();
    }
  }

  //===========================================================================
  // Mark screen for redraw
  //===========================================================================
  void requestRedraw() {
    needsRedraw = true;
  }

  //===========================================================================
  // Get stack size
  //===========================================================================
  int getStackSize() {
    return stackSize;
  }
};

#endif
