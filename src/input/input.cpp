#include "input.h"

InputManager::InputManager(
    uint8_t inputPin
)
    : pin(inputPin),
      lastRaw(0)
{
}

void InputManager::begin()
{
    pinMode(
        pin,
        INPUT
    );
}

uint16_t InputManager::readRaw()
{
    lastRaw = analogRead(pin);

    return lastRaw;
}

bool InputManager::valid(
    uint16_t value
) const
{
    /*
      Arduino UNO ADC range:

      0 - 1023

      This validation boundary allows
      a real pulse sensor to replace the
      potentiometer in the future.
    */

    return value <= 1023;
}

uint16_t InputManager::getLastRaw() const
{
    return lastRaw;
}