# Nook Thermostat Framework

A modular screen-based UI framework for ESP32 e-ink thermostat.

## Architecture

```
┌──────────────────┐
│  thermostat.ino  │  Main loop
└────────┬─────────┘
         │
    ┌────┴────┐
    │         │
    ▼         ▼
┌─────────┐ ┌──────────────┐
│ Button  │ │   Screen     │
│ Handler │ │   Manager    │
└─────────┘ └──────┬───────┘
                   │
            ┌──────┴──────┐
            │   Screen    │  Stack
            │   Stack     │
            └──────┬──────┘
                   │
         ┌─────────┼─────────┐
         ▼         ▼         ▼
    ┌────────┐ ┌──────┐ ┌──────┐
    │  Home  │ │ Menu │ │ Set  │
    │ Screen │ │Screen│ │Target│
    └────────┘ └──────┘ └──────┘
```

## Files

- **thermostat.ino** - Main entry point
- **ScreenManager.h** - Screen stack and transitions
- **Screen.h** - Base class for all screens
- **ButtonHandler.h** - Routes button input to screens
- **HomeScreen.h** - Example home screen implementation

## Button Mapping

```
┌────┬────┬────┬────┐
│ A  │ S  │ D  │ F  │
└────┴────┴────┴────┘
```

- **A (Left)** - Back/Menu/Cancel
- **S (Second Left)** - Down/Prev/Decrease
- **D (Second Right)** - Up/Next/Increase  
- **F (Right)** - OK/Select/Save

## How to Test

1. Upload `thermostat.ino` to your ESP32-L board
2. Open Serial Monitor (115200 baud)
3. Type commands:
   - `a` = MENU button
   - `s` = Decrease temperature
   - `d` = Increase temperature
   - `f` = OK button

## Creating New Screens

1. Create a new `.h` file (e.g., `MenuScreen.h`)
2. Inherit from `Screen` class
3. Implement virtual methods:

```cpp
#include "Screen.h"
#include "ScreenManager.h"

class MenuScreen : public Screen {
public:
  void onEnter() override {
    Serial.println("Menu screen entered");
  }

  void draw() override {
    // Draw your screen
    Serial.println("MENU SCREEN");
  }

  bool onButtonA(ScreenManager* manager) override {
    // Go back
    manager->popScreen();
    return true;
  }

  bool onButtonF(ScreenManager* manager) override {
    // Select something
    return true;
  }
};
```

4. Push it onto the stack:
```cpp
manager->pushScreen(new MenuScreen());
```

## Screen Lifecycle

```
┌─────────┐
│ onEnter │  ← Called when pushed
└────┬────┘
     │
     ▼
┌─────────┐
│  draw   │  ← Called when needs redraw
└────┬────┘
     │
     ▼
┌─────────┐
│ update  │  ← Called every loop (optional)
└────┬────┘
     │
     ▼
┌─────────┐
│ onExit  │  ← Called when popped
└─────────┘
```

## Next Steps

1. ✅ Framework complete
2. ⏳ Add display integration (replace Serial with EPD)
3. ⏳ Implement Menu screen
4. ⏳ Implement Set Target screen
5. ⏳ Add graphics (Nook character, icons)
6. ⏳ Add temperature sensor
7. ⏳ Add HVAC control

## Current Status

**Phase 1: Framework** ✅
- Screen stack management
- Button input handling
- State machine
- Basic home screen example
