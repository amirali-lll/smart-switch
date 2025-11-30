#ifndef LED_CONTROL_H
#define LED_CONTROL_H

#include <Arduino.h>

#define LED_PIN LED_BUILTIN // GPIO1 (Active LOW)

void initLED();
void blinkLED(int times, unsigned int delayMs);

#endif // LED_CONTROL_H
