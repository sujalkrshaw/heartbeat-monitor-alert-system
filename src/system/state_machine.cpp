#include "state_machine.h"

StateMachine::StateMachine()
    : state(SystemState::INIT)
{
}

void StateMachine::begin()
{
    state = SystemState::WAITING;
}

void StateMachine::update(
    uint16_t bpm,
    bool inputValid
)
{
    // --------------------------------
    // SENSOR ERROR
    // --------------------------------

    if (!inputValid)
    {
        state = SystemState::SENSOR_ERROR;

        return;
    }

    // --------------------------------
    // WAITING
    // --------------------------------

    if (bpm == 0)
    {
        state = SystemState::WAITING;

        return;
    }

    // --------------------------------
    // STATE MACHINE
    // --------------------------------

    switch (state)
    {
        case SystemState::LOW_ALERT:

            if (bpm > 50)
            {
                if (bpm > 105)
                {
                    state =
                        SystemState::HIGH_ALERT;
                }
                else
                {
                    state =
                        SystemState::NORMAL;
                }
            }

            break;


        case SystemState::HIGH_ALERT:

            if (bpm < 100)
            {
                if (bpm < 45)
                {
                    state =
                        SystemState::LOW_ALERT;
                }
                else
                {
                    state =
                        SystemState::NORMAL;
                }
            }

            break;


        default:

            if (bpm < 45)
            {
                state =
                    SystemState::LOW_ALERT;
            }

            else if (bpm > 105)
            {
                state =
                    SystemState::HIGH_ALERT;
            }

            else if (
                bpm >= 50 &&
                bpm <= 100
            )
            {
                state =
                    SystemState::NORMAL;
            }

            break;
    }
}

SystemState StateMachine::getState() const
{
    return state;
}

const char* StateMachine::getName() const
{
    switch (state)
    {
        case SystemState::INIT:
            return "INIT";

        case SystemState::WAITING:
            return "WAITING";

        case SystemState::NORMAL:
            return "NORMAL";

        case SystemState::LOW_ALERT:
            return "LOW ALERT";

        case SystemState::HIGH_ALERT:
            return "HIGH ALERT";

        case SystemState::SENSOR_ERROR:
            return "SENSOR ERROR";
    }

    return "UNKNOWN";
}