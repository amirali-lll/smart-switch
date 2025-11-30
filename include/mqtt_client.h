#ifndef MQTT_CLIENT_H
#define MQTT_CLIENT_H

#include <Arduino.h>
#include "relay_control.h"

void setupMQTT();
void handleMQTT();
void publishRelayState(RelayState state);

#endif // MQTT_CLIENT_H
