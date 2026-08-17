#ifndef DIAGNOSTICS_H
#define DIAGNOSTICS_H

#include <Arduino.h>

class Diagnostics
{
public:

    void begin();

    void startup();

    void heartbeat(
        uint16_t setBpm,
        uint16_t measuredBpm,
        uint32_t interval
    );

    void status(
        uint16_t adc,
        uint16_t setBpm,
        uint16_t measuredBpm,
        uint32_t interval,
        const char* state,
        bool green,
        bool red,
        bool buzzer
    );
};

#endif