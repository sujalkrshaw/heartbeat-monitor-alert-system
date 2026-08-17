#ifndef INPUT_H
#define INPUT_H

#include <Arduino.h>

class InputManager
{
public:

    explicit InputManager(uint8_t pin);

    void begin();

    uint16_t readRaw();

    bool valid(uint16_t value) const;

    uint16_t getLastRaw() const;

private:

    uint8_t pin;

    uint16_t lastRaw;
};

#endif