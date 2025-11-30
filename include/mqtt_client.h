#ifndef MQTT_CLIENT_H
#define MQTT_CLIENT_H

#include <Arduino.h>

void setupMQTT();
void handleMQTT();
void publishRelay1State();
void publishRelay2State();
void publishDiscoveryConfig();

#endif // MQTT_CLIENT_H
