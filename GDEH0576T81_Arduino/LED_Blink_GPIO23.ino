/*
 * Simple LED Blink on GPIO 23
 * Blinks an LED connected to GPIO 23 with a 1 second interval
 */

const int LED_PIN = 18;  // GPIO 23

void setup() {
  // Initialize GPIO 23 as output
  pinMode(LED_PIN, OUTPUT);

  // Optional: Initialize serial for debugging
  Serial.begin(115200);
  Serial.println("LED Blink Started on GPIO 23");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);   // Turn LED on
  Serial.println("LED ON");
  delay(1000);                   // Wait 1 second

  digitalWrite(LED_PIN, LOW);    // Turn LED off
  Serial.println("LED OFF");
  delay(1000);                   // Wait 1 second
}
