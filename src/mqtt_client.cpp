#include "mqtt_client.h"
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include "config.h"
#include "relay_control.h"

WiFiClient espClient;
PubSubClient mqttClient(espClient);

extern RelayState currentRelayState;

void mqttCallback(char *topic, byte *payload, unsigned int length)
{
    // Convert payload to string
    String message;
    for (unsigned int i = 0; i < length; i++)
    {
        message += (char)payload[i];
    }

    // Parse command: "0", "1", "2", or "3"
    if (message.length() == 1 && message[0] >= '0' && message[0] <= '3')
    {
        RelayState newState = static_cast<RelayState>(message[0] - '0');
        currentRelayState = newState;
        setRelayState(currentRelayState);
        publishRelayState(currentRelayState);
    }
}

void reconnectMQTT()
{
    while (!mqttClient.connected())
    {
        if (mqttClient.connect(MQTT_CLIENT_ID, MQTT_USER, MQTT_PASSWORD))
        {
            mqttClient.subscribe(MQTT_COMMAND_TOPIC);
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

void publishRelayState(RelayState state)
{
    char stateStr[2];
    stateStr[0] = '0' + state;
    stateStr[1] = '\0';
    mqttClient.publish(MQTT_STATE_TOPIC, stateStr, true);
}
