#include "ota_config.h"
#include <ArduinoOTA.h>

void setupOTA()
{
  ArduinoOTA.begin();
}

void handleOTA()
{
  ArduinoOTA.handle();
}
