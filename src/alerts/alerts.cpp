#include "alerts.h"

AlertManager::AlertManager(
    uint8_t buzzer,
    uint8_t green,
    uint8_t red
)
    : buzzerPin(buzzer),
      greenPin(green),
      redPin(red),
      lastToggle(0),
      buzzerState(false)
{
}

void AlertManager::begin()
{
    pinMode(
        buzzerPin,
        OUTPUT
    );

    pinMode(
        greenPin,
        OUTPUT
    );

    pinMode(
        redPin,
        OUTPUT
    );

    digitalWrite(
        greenPin,
        LOW
    );

    digitalWrite(
        redPin,
        LOW
    );

    noTone(buzzerPin);
}

void AlertManager::update(
    SystemState state,
    uint32_t now
)
{
    // -----------------------------
    // NORMAL
    // -----------------------------

    if (state == SystemState::NORMAL)
    {
        digitalWrite(
            greenPin,
            HIGH
        );

        digitalWrite(
            redPin,
            LOW
        );

        buzzerState = false;

        noTone(buzzerPin);

        return;
    }

    // -----------------------------
    // ALERT
    // -----------------------------

    if (
        state == SystemState::LOW_ALERT ||
        state == SystemState::HIGH_ALERT
    )
    {
        digitalWrite(
            greenPin,
            LOW
        );

        digitalWrite(
            redPin,
            HIGH
        );

        if (
            (uint32_t)(
                now - lastToggle
            ) >= 500
        )
        {
            lastToggle = now;

            buzzerState =
                !buzzerState;

            if (buzzerState)
            {
                tone(
                    buzzerPin,
                    2000
                );
            }
            else
            {
                noTone(
                    buzzerPin
                );
            }
        }

        return;
    }

    // -----------------------------
    // WAITING / ERROR
    // -----------------------------

    digitalWrite(
        greenPin,
        LOW
    );

    digitalWrite(
        redPin,
        LOW
    );

    buzzerState = false;

    noTone(buzzerPin);
}

bool AlertManager::buzzerActive() const
{
    return buzzerState;
}