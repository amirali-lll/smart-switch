#include <Arduino.h>
#include "config.h"
#include "wifi_config.h"
#include "ota_config.h"
#include "mqtt_client.h"
#include "relay_control.h"
#include "led_control.h"
#include "touch_sensor.h"

RelayState currentRelayState = R1_OFF_R2_ON;

void setup()
{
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
