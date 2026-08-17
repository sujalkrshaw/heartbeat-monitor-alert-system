#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include <Wire.h>

#include <LiquidCrystal_I2C.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "../system/state_machine.h"

class DisplayManager
{
public:

    DisplayManager();

    bool begin();

    void update(
        uint16_t bpm,
        uint16_t setBpm,
        SystemState state
    );

    bool lcdOk() const;

    bool oledOk() const;

private:

    LiquidCrystal_I2C lcd;

    Adafruit_SSD1306 oled;

    bool lcdAvailable;

    bool oledAvailable;
};

#endif