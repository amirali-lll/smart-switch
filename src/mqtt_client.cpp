#include "mqtt_client.h"
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include "config.h"
#include "relay_control.h"

WiFiClient espClient;
PubSubClient mqttClient(espClient);

void mqttCallback(char *topic, byte *payload, unsigned int length)
{
    // Convert payload to string
    String message;
    for (unsigned int i = 0; i < length; i++)
    {
        message += (char)payload[i];
    }

    // Handle Relay 1 commands
    if (strcmp(topic, MQTT_RELAY1_COMMAND_TOPIC) == 0)
    {
        if (message == "ON")
        {
            setRelay1(true);
            publishRelay1State();
        }
        else if (message == "OFF")
        {
            setRelay1(false);
            publishRelay1State();
        }
    }
    // Handle Relay 2 commands
    else if (strcmp(topic, MQTT_RELAY2_COMMAND_TOPIC) == 0)
    {
        if (message == "ON")
        {
            setRelay2(true);
            publishRelay2State();
        }
        else if (message == "OFF")
        {
            setRelay2(false);
            publishRelay2State();
        }
    }
}

void reconnectMQTT()
{
    while (!mqttClient.connected())
    {
        if (mqttClient.connect(MQTT_CLIENT_ID, MQTT_USER, MQTT_PASSWORD))
        {
            mqttClient.subscribe(MQTT_RELAY1_COMMAND_TOPIC);
            mqttClient.subscribe(MQTT_RELAY2_COMMAND_TOPIC);
        }
        else
        {
            delay(5000);
        }
    }
}

void setupMQTT()
{
    mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
    mqttClient.setCallback(mqttCallback);
    reconnectMQTT();
}

void handleMQTT()
{
    if (!mqttClient.connected())
    {
        reconnectMQTT();
    }
    mqttClient.loop();
}

void publishRelay1State()
{
    const char *state = getRelay1State() ? "ON" : "OFF";
    mqttClient.publish(MQTT_RELAY1_STATE_TOPIC, state, true);
}

void publishRelay2State()
{
    const char *state = getRelay2State() ? "ON" : "OFF";
    mqttClient.publish(MQTT_RELAY2_STATE_TOPIC, state, true);
}
