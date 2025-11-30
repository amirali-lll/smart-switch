#ifndef TOUCH_SENSOR_H
#define TOUCH_SENSOR_H

#include <Arduino.h>

#define TOUCH_SENSOR_PIN 2 // GPIO2 (Active LOW)
#define DEBOUNCE_DELAY 50  // milliseconds

void initTouchSensor();
bool isTouchDetected();

#endif // TOUCH_SENSOR_H
