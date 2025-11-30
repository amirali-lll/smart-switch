#include "mqtt_client.h"
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "config.h"
#include "relay_control.h"

WiFiClient espClient;
PubSubClient mqttClient(espClient);

void publishDiscoveryConfig()
{
    // Increase buffer size for discovery messages
    mqttClient.setBufferSize(512);

    // Discovery config for Relay 1
    StaticJsonDocument<400> doc1;
    doc1["name"] = RELAY1_NAME;
    doc1["unique_id"] = "smart_switch_01_relay1";
    doc1["command_topic"] = MQTT_RELAY1_COMMAND_TOPIC;
    doc1["state_topic"] = MQTT_RELAY1_STATE_TOPIC;
    doc1["payload_on"] = "ON";
    doc1["payload_off"] = "OFF";
    doc1["optimistic"] = false;
    doc1["retain"] = true;

    JsonObject device1 = doc1.createNestedObject("device");
    device1["name"] = DEVICE_NAME;
    device1["model"] = DEVICE_MODEL;
    device1["manufacturer"] = DEVICE_MANUFACTURER;
    device1["sw_version"] = APP_VERSION;
    JsonArray identifiers1 = device1.createNestedArray("identifiers");
    identifiers1.add(MQTT_CLIENT_ID);

    char buffer1[400];
    serializeJson(doc1, buffer1);
    mqttClient.publish(MQTT_RELAY1_DISCOVERY_TOPIC, buffer1, true);

    // Discovery config for Relay 2
    StaticJsonDocument<400> doc2;
    doc2["name"] = RELAY2_NAME;
    doc2["unique_id"] = "smart_switch_01_relay2";
    doc2["command_topic"] = MQTT_RELAY2_COMMAND_TOPIC;
    doc2["state_topic"] = MQTT_RELAY2_STATE_TOPIC;
    doc2["payload_on"] = "ON";
    doc2["payload_off"] = "OFF";
    doc2["optimistic"] = false;
    doc2["retain"] = true;

    JsonObject device2 = doc2.createNestedObject("device");
    device2["name"] = DEVICE_NAME;
    device2["model"] = DEVICE_MODEL;
    device2["manufacturer"] = DEVICE_MANUFACTURER;
    device2["sw_version"] = APP_VERSION;
    JsonArray identifiers2 = device2.createNestedArray("identifiers");
    identifiers2.add(MQTT_CLIENT_ID);

    char buffer2[400];
    serializeJson(doc2, buffer2);
    mqttClient.publish(MQTT_RELAY2_DISCOVERY_TOPIC, buffer2, true);

    // Reset buffer size to default
    mqttClient.setBufferSize(256);
}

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
            // Publish discovery config for Home Assistant
            publishDiscoveryConfig();

            // Subscribe to command topics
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
