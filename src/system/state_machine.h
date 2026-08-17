#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include <Arduino.h>

enum class SystemState
{
    INIT,

    WAITING,

    NORMAL,

    LOW_ALERT,

    HIGH_ALERT,

    SENSOR_ERROR
};

class StateMachine
{
public:

    StateMachine();

    void begin();

    void update(
        uint16_t bpm,
        bool inputValid
    );

    SystemState getState() const;

    const char* getName() const;

private:

    SystemState state;
};

#endif