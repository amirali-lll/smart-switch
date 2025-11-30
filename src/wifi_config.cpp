#include "wifi_config.h"
#include <ESP8266WiFi.h>
#include "config.h"

void connectToWiFi()
{

    WiFi.mode(WIFI_STA);

    // Static IP configuration
    IPAddress local_IP(STATIC_IP_ADDR);
    IPAddress gateway(GATEWAY_ADDR);
    IPAddress subnet(SUBNET_MASK);
    WiFi.config(local_IP, gateway, subnet);

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.waitForConnectResult() != WL_CONNECTED)
    {
        delay(2000);
        ESP.restart();
    }
}
