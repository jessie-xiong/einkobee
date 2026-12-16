#ifndef PAIR_PHONE_SCREEN_H
#define PAIR_PHONE_SCREEN_H

#include "Screen.h"
#include "ScreenManager.h"
#include "Graphics.h"
#include "Font.h"
#include "DisplayHelper.h"
#include <WiFi.h>

class PairPhoneScreen : public Screen {
private:
  bool wifiStarted = false;

public:
  PairPhoneScreen() {
    Serial.println("PairPhoneScreen: Constructor");
  }

  void onEnter() override {
    Serial.println("=== Pair Phone Screen ===");
    startWiFi();
  }

  void onExit() override {
    Serial.println("Exiting Pair Phone Screen");
    if (wifiStarted) {
      WiFi.softAPdisconnect(true);
      wifiStarted = false;
    }
  }

  void startWiFi() {
    Serial.println("\nStarting WiFi AP...");
    WiFi.mode(WIFI_AP);
    WiFi.softAP("Nook-Setup", "nook1234");
    Serial.print("AP IP: ");
    Serial.println(WiFi.softAPIP());
    wifiStarted = true;
  }

  void draw() override {
    Serial.println("PairPhoneScreen: Draw() called - display disabled to save RAM");
    Serial.println("Just showing Serial info for now...");
    Serial.println("");
    Serial.println("=================================");
    Serial.println("  PAIR YOUR PHONE");
    Serial.println("=================================");
    Serial.println("  Network: Nook-Setup");
    Serial.println("  Password: nook1234");
    Serial.println("=================================");
  }

  bool onButtonA(ScreenManager* manager) override {
    // Cancel - go back
    return false;  // Let default handler pop screen
  }

  bool onButtonF(ScreenManager* manager) override {
    // Scan button (placeholder for now)
    Serial.println("Scan pressed - waiting for phone connection...");
    return true;
  }
};

#endif
