#include <Arduino.h>
#include "config.h"
#include "wifi_config.h"
#include "ota_config.h"
#include "mqtt_client.h"
#include "relay_control.h"
#include "led_control.h"
#include "touch_sensor.h"
#include <Ticker.h>

RelayState currentRelayState = R1_OFF_R2_ON;

// Watchdog timer configuration
Ticker secondTick;
volatile int watchdogCount = 0;
const int WATCHDOG_TIMEOUT = 30; // 30 seconds timeout

void IRAM_ATTR ISRwatchdog()
{
  watchdogCount++;
  if (watchdogCount >= WATCHDOG_TIMEOUT)
  {
    ESP.reset();
  }
}

void setup()
{
  // Initialize watchdog timer
  secondTick.attach(1, ISRwatchdog);

  // Initialize hardware
  initLED();
  initRelays();
  initTouchSensor();

  // Startup indication
  blinkLED(3, 200);

  // Initialize networking
  connectToWiFi();
  setupOTA();
  setupMQTT();

  // Publish initial states
  publishRelay1State();
  publishRelay2State();

  // Ready indication
  blinkLED(2, 100);
}

void loop()
{
  // Reset watchdog counter - device is alive
  watchdogCount = 0;

  handleOTA();
  handleMQTT();

  if (isTouchDetected())
  {
    currentRelayState = getNextRelayState(currentRelayState);
    setRelayState(currentRelayState);
    publishRelay1State();
    publishRelay2State();
  }
}
