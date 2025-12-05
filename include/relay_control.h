#ifndef RELAY_CONTROL_H
#define RELAY_CONTROL_H

#include <Arduino.h>

// Pin definitions
#define RELAY1_PIN 0 // GPIO0 (Active HIGH)
#define RELAY2_PIN 3 // GPIO3 (Active HIGH)

// Relay states (0=00, 1=01, 2=10, 3=11)
enum RelayState : uint8_t
{
    BOTH_OFF = 0,
    R1_OFF_R2_ON = 1,
    R1_ON_R2_OFF = 2,
    BOTH_ON = 3
};

void initRelays();
void setRelayState(RelayState state);
RelayState getNextRelayState(RelayState current);
void setRelay1(bool on);
void setRelay2(bool on);
bool getRelay1State();
bool getRelay2State();

#endif // RELAY_CONTROL_H
