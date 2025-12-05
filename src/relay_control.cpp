#include "relay_control.h"

static bool relay1On = false;
static bool relay2On = false;

void initRelays()
{
    pinMode(RELAY1_PIN, OUTPUT);
    pinMode(RELAY2_PIN, OUTPUT);
    // Initial safe state: Both relays OFF
    setRelayState(BOTH_OFF);
}

void setRelayState(RelayState state)
{
    // CRITICAL: RELAYS ARE ACTIVE HIGH (HIGH = ON, LOW = OFF)
    switch (state)
    {
    case BOTH_OFF:
        digitalWrite(RELAY1_PIN, LOW);
        digitalWrite(RELAY2_PIN, LOW);
        relay1On = false;
        relay2On = false;
        break;
    case R1_OFF_R2_ON:
        digitalWrite(RELAY1_PIN, LOW);
        digitalWrite(RELAY2_PIN, HIGH);
        relay1On = false;
        relay2On = true;
        break;
    case R1_ON_R2_OFF:
        digitalWrite(RELAY1_PIN, HIGH);
        digitalWrite(RELAY2_PIN, LOW);
        relay1On = true;
        relay2On = false;
        break;
    case BOTH_ON:
        digitalWrite(RELAY1_PIN, HIGH);
        digitalWrite(RELAY2_PIN, HIGH);
        relay1On = true;
        relay2On = true;
        break;
    }
}

RelayState getNextRelayState(RelayState current)
{
    return static_cast<RelayState>((current + 1) % 4);
}

void setRelay1(bool on)
{
    relay1On = on;
    digitalWrite(RELAY1_PIN, on ? HIGH : LOW); // Active HIGH
}

void setRelay2(bool on)
{
    relay2On = on;
    digitalWrite(RELAY2_PIN, on ? HIGH : LOW); // Active HIGH
}

bool getRelay1State()
{
    return relay1On;
}

bool getRelay2State()
{
    return relay2On;
}
