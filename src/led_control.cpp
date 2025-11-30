#include "led_control.h"

void initLED()
{
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, HIGH); // LED OFF (Active LOW)
}

void blinkLED(int times, unsigned int delayMs)
{
    for (int i = 0; i < times; i++)
    {
        digitalWrite(LED_PIN, LOW); // LED ON
        delay(delayMs);
        digitalWrite(LED_PIN, HIGH); // LED OFF
        delay(delayMs);
    }
}
