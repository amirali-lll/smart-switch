#include "touch_sensor.h"

static bool lastTouchState = HIGH;
static unsigned long lastDebounceTime = 0;

void initTouchSensor()
{
    pinMode(TOUCH_SENSOR_PIN, INPUT);
}

bool isTouchDetected()
{
    bool touchReading = digitalRead(TOUCH_SENSOR_PIN);

    // Touch detected (Active LOW) and debounce time passed
    if (touchReading == LOW && lastTouchState == HIGH &&
        (millis() - lastDebounceTime) > DEBOUNCE_DELAY)
    {
        lastDebounceTime = millis();
        lastTouchState = touchReading;
        return true;
    }

    lastTouchState = touchReading;
    return false;
}
