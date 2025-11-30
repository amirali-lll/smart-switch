#include "relay_control.h"

void initRelays()
{
    pinMode(RELAY1_PIN, OUTPUT);
    pinMode(RELAY2_PIN, OUTPUT);
    // Initial safe state: Both relays OFF
    setRelayState(BOTH_OFF);
}

void setRelayState(RelayState state)
{
    // CRITICAL: RELAYS ARE ACTIVE LOW (LOW = ON, HIGH = OFF)
    switch (state)
    {
    case BOTH_OFF:
        digitalWrite(RELAY1_PIN, HIGH);
        digitalWrite(RELAY2_PIN, HIGH);
        break;
    case R1_OFF_R2_ON:
        digitalWrite(RELAY1_PIN, HIGH);
        digitalWrite(RELAY2_PIN, LOW);
        break;
    case R1_ON_R2_OFF:
        digitalWrite(RELAY1_PIN, LOW);
        digitalWrite(RELAY2_PIN, HIGH);
        break;
    case BOTH_ON:
        digitalWrite(RELAY1_PIN, LOW);
        digitalWrite(RELAY2_PIN, LOW);
        break;
    }
}

RelayState getNextRelayState(RelayState current)
{
    return static_cast<RelayState>((current + 1) % 4);
}
