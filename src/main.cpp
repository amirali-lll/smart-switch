#include <Arduino.h>
#include "config.h"
#include "wifi_config.h"
#include "ota_config.h"

void setup()
{
  Serial.begin(115200);
  Serial.println();
  Serial.println("Booting " APP_VERSION);

  connectToWiFi();
  setupOTA();
}

void loop()
{
  handleOTA();
}