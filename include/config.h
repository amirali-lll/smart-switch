#ifndef CONFIG_H
#define CONFIG_H

#include "secrets.h"

// Application version
#define APP_VERSION "v0.0.1"

// Static IP Configuration
#define STATIC_IP_ADDR 192, 168, 100, 100
#define GATEWAY_ADDR 192, 168, 100, 1
#define SUBNET_MASK 255, 255, 255, 0

// MQTT Configuration
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "smart-switch-01"
#define MQTT_STATE_TOPIC "home/switch/state"
#define MQTT_COMMAND_TOPIC "home/switch/command"

#endif // CONFIG_H
