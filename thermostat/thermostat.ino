//=============================================================================
// Nook Thermostat - Main File
// E-Ink Thermostat UI Framework
//=============================================================================

#include "Display_EPD_W21_spi.h"
#include "Display_EPD_W21.h"
#include "Graphics.h"
#include "Font.h"
#include "DisplayHelper.h"
#include "ThermostatState.h"
#include "ScreenManager.h"
#include "ButtonHandler.h"
#include "HomeScreen.h"

// LED Pins
const int LED_RED = 22;   // Red LED - Heating (was GPIO 1 = UART TX, which silenced Serial output)
const int LED_GREEN = 21;  // Green LED - Heating AND Cooling (active indicator)
const int LED_BLUE = 19;   // Blue LED - Cooling

// Physical Button Pins (adjust these to your actual wiring!)
const int BTN_MENU = 26;   // Yellow button - MENU (left)
const int BTN_MINUS = 25;  // Blue button - MINUS (down)
const int BTN_PLUS = 32;   // Red button - PLUS (up)
const int BTN_OK = 33;     // Green button - OK (right)

// Button state tracking for debouncing
bool lastBtnMenu = HIGH;
bool lastBtnMinus = HIGH;
bool lastBtnPlus = HIGH;
bool lastBtnOk = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;  // 50ms debounce

// Global objects
ThermostatState thermostatState;
ScreenManager screenManager;
ButtonHandler buttonHandler;

//=============================================================================
void setup() {
  // Initialize serial for debugging and button input
  Serial.begin(115200);
  delay(1000);

  Serial.println("=== Nook Thermostat Starting ===");

  // Initialize display pins
  pinMode(A14, INPUT);  //BUSY
  pinMode(A15, OUTPUT); //RES
  pinMode(A16, OUTPUT); //DC
  pinMode(A17, OUTPUT); //CS
  pinMode(18, OUTPUT);  //SCL
  pinMode(23, OUTPUT);  //SDA
  digitalWrite(A17, HIGH); //CS idle high before the first command
  EPD_W21_SPI_begin();

  Serial.println("Display pins initialized");

  // Initialize physical button pins (INPUT_PULLUP = internal pull-up resistor)
  pinMode(BTN_MENU, INPUT_PULLUP);
  pinMode(BTN_MINUS, INPUT_PULLUP);
  pinMode(BTN_PLUS, INPUT_PULLUP);
  pinMode(BTN_OK, INPUT_PULLUP);
  Serial.println("Physical buttons initialized (26=MENU, 25=MINUS, 32=PLUS, 33=OK)");

  // Initialize LED pins
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_BLUE, LOW);
  Serial.println("LEDs initialized: Red(22), Green(21), Blue(19)");

  // Initialize graphics system
  Serial.println("Initializing graphics...");
  if (!Graphics::init()) {
    Serial.println("ERROR: Graphics init failed!");
  }

  // Initialize E-Ink display - FULL REFRESH FIRST to clear screen to white
  Serial.println("Clearing display...");
  EPD_init();
  Display_All_White();
  EPD_sleep();
  Serial.println("Display cleared!");

  // Now switch to PARTIAL REFRESH MODE for fast updates
  Serial.println("Enabling partial refresh mode...");
  EPD_init_Part();  // ends powered on; DisplayHelper::idle() powers off after the first draw
  Serial.println("Partial refresh enabled!");

  // Initialize screen manager and show home screen
  screenManager.init();
  screenManager.pushScreen(new HomeScreen());

  Serial.println("=== Ready! ===");
  Serial.println("Commands: a=Left/Back, s=Down/Prev, d=Up/Next, f=Right/OK");
  Serial.println("Test: r=Refresh current screen (no stack operations)");
  Serial.println();
}

//=============================================================================
void loop() {
  // Check for button input from serial
  if (Serial.available() > 0) {
    char cmd = Serial.read();

    // Convert to lowercase
    if (cmd >= 'A' && cmd <= 'Z') {
      cmd = cmd + 32;
    }

    // Handle button press
    if (cmd == 'a' || cmd == 's' || cmd == 'd' || cmd == 'f') {
      Serial.print("Button pressed: ");
      Serial.println(cmd);

      buttonHandler.handleButton(cmd, &screenManager);
    }
    // Test: refresh current screen without any stack operations
    else if (cmd == 'r') {
      Serial.println("=== REFRESH TEST (bypassing screen manager) ===");
      unsigned long testStart = millis();

      // Just redraw current screen directly
      screenManager.getCurrentScreen()->draw();

      unsigned long testEnd = millis();
      Serial.print("Total time (draw + display): ");
      Serial.print(testEnd - testStart);
      Serial.println(" ms");
      Serial.println("(Check DisplayHelper timing above for display-only time)");
    }
  }

  // Check physical buttons (INPUT_PULLUP, so LOW = pressed)
  bool btnMenuPressed = (digitalRead(BTN_MENU) == LOW);
  bool btnMinusPressed = (digitalRead(BTN_MINUS) == LOW);
  bool btnPlusPressed = (digitalRead(BTN_PLUS) == LOW);
  bool btnOkPressed = (digitalRead(BTN_OK) == LOW);

  // Simple debouncing: only trigger on button press (transition from HIGH to LOW)
  if (btnMenuPressed && !lastBtnMenu) {
    Serial.println("Physical button pressed: MENU (GPIO 26)");
    buttonHandler.handleButton('a', &screenManager);  // Map to 'a' (left/back)
    lastDebounceTime = millis();
  }
  if (btnMinusPressed && !lastBtnMinus) {
    Serial.println("Physical button pressed: MINUS (GPIO 25)");
    buttonHandler.handleButton('s', &screenManager);  // Map to 's' (down/prev)
    lastDebounceTime = millis();
  }
  if (btnPlusPressed && !lastBtnPlus) {
    Serial.println("Physical button pressed: PLUS (GPIO 32)");
    buttonHandler.handleButton('d', &screenManager);  // Map to 'd' (up/next)
    lastDebounceTime = millis();
  }
  if (btnOkPressed && !lastBtnOk) {
    Serial.println("Physical button pressed: OK (GPIO 33)");
    buttonHandler.handleButton('f', &screenManager);  // Map to 'f' (right/OK)
    lastDebounceTime = millis();
  }

  // Store button states for next loop
  lastBtnMenu = btnMenuPressed;
  lastBtnMinus = btnMinusPressed;
  lastBtnPlus = btnPlusPressed;
  lastBtnOk = btnOkPressed;

  // Update LEDs based on heating/cooling state
  if (thermostatState.isHeating()) {
    // HEATING: Red + Green ON, Blue OFF
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_BLUE, LOW);
  } else if (thermostatState.isCooling()) {
    // COOLING: Green + Blue ON, Red OFF
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_BLUE, HIGH);
  } else {
    // IDLE: All OFF
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_BLUE, LOW);
  }

  // Update current screen (draws to display if needed)
  screenManager.update();
  DisplayHelper::idle();  // power the panel off after updates stop

  delay(50);  // Longer delay for E-ink refresh
}
