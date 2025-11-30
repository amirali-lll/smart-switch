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

// MQTT Topics - Separate topics for each relay
#define MQTT_RELAY1_STATE_TOPIC "home/switch/relay1/state"
#define MQTT_RELAY1_COMMAND_TOPIC "home/switch/relay1/command"
#define MQTT_RELAY2_STATE_TOPIC "home/switch/relay2/state"
#define MQTT_RELAY2_COMMAND_TOPIC "home/switch/relay2/command"

#endif // CONFIG_H
