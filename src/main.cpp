#include <Arduino.h>
#include "config.h"
#include "wifi_config.h"
#include "ota_config.h"
// Pin definitions
#define TOUCH_SENSOR_PIN 2 // GPIO2 (Input, must be HIGH at boot)
#define RELAY1_PIN 0       // GPIO0 (Output, must be HIGH at boot)
#define RELAY2_PIN 3       // GPIO3 (Output, NO Serial/Println/Begin allowed!)
#define LED_PIN  LED_BUILTIN // GPIO16 (Output, Active LOW)

// Variables for touch sensor and relay states
// lastTouchState = HIGH is correct for the default (untouched) state of the Active LOW sensor.
bool lastTouchState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

// State variable (0=00, 1=01, 2=10, 3=11)
uint8_t relayState = 1;

// --- CRITICAL: RELAYS ARE ACTIVE LOW (LOW = ON, HIGH = OFF) ---
void setRelayState(uint8_t state)
{
  switch (state)
  {
  case 0: // Both OFF (Relays need HIGH)
    digitalWrite(RELAY1_PIN, HIGH);
    digitalWrite(RELAY2_PIN, HIGH);
    break;
  case 1: // R1 OFF, R2 ON (R1=HIGH, R2=LOW)
    digitalWrite(RELAY1_PIN, HIGH);
    digitalWrite(RELAY2_PIN, LOW);
    break;
  case 2: // R1 ON, R2 OFF (R1=LOW, R2=HIGH)
    digitalWrite(RELAY1_PIN, LOW);
    digitalWrite(RELAY2_PIN, HIGH);
    break;
  case 3: // Both ON (Relays need LOW)
    digitalWrite(RELAY1_PIN, LOW);
    digitalWrite(RELAY2_PIN, LOW);
    break;
  }

  // NOTE: All Serial.println() calls were removed due to GPIO1 usage
}

void setup()
{

  // Set all pins to output first, ensuring GPIO0 and GPIO1 are HIGH initially.
  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);
  pinMode(TOUCH_SENSOR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  for (int i = 0; i < 3; i++)
  {
    digitalWrite(LED_PIN, LOW); // LED ON (Active LOW)
    delay(200);
    digitalWrite(LED_PIN, HIGH); // LED OFF
    delay(200);
  }

  // Initial safe state: Both relays OFF (HIGH for Active LOW relays)
  relayState = 0;
  setRelayState(relayState);

  // All Serial.begin/print/println calls must be removed.
  connectToWiFi(); // Only run if you are SURE you don't need the serial pins
  setupOTA(); // Same here.
  for (int i = 0; i < 2; i++)
  {
    digitalWrite(LED_PIN, LOW); // LED ON (Active LOW)
    delay(100);
    digitalWrite(LED_PIN, HIGH); // LED OFF
    delay(100);
  }

}

void loop()
{
  handleOTA();

  // Read touch sensor
  bool touchReading = digitalRead(TOUCH_SENSOR_PIN);

  // if touch detected (Active LOW) and debounce time passed change relay state
  if (touchReading == LOW && lastTouchState == HIGH && (millis() - lastDebounceTime) > debounceDelay)
  {
    // Update debounce timer
    lastDebounceTime = millis();

    // Change relay state
    relayState = (relayState + 1) % 4; // Cycle through 0-3
    setRelayState(relayState);
  }
  lastTouchState = touchReading;
}