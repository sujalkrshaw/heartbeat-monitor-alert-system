#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

namespace Config
{
    // -----------------------------
    // INPUT
    // -----------------------------
    constexpr uint8_t POT_PIN = A0;

    // -----------------------------
    // OUTPUTS
    // -----------------------------
    constexpr uint8_t BUZZER_PIN = 8;
    constexpr uint8_t GREEN_LED_PIN = 9;
    constexpr uint8_t RED_LED_PIN = 10;

    // -----------------------------
    // I2C ADDRESSES
    // -----------------------------
    constexpr uint8_t LCD_ADDRESS = 0x27;
    constexpr uint8_t OLED_ADDRESS = 0x3C;

    // -----------------------------
    // BPM RANGE
    // -----------------------------
    constexpr uint16_t MIN_BPM = 40;
    constexpr uint16_t MAX_BPM = 140;

    // -----------------------------
    // EDUCATIONAL THRESHOLDS
    // -----------------------------
    constexpr uint16_t LOW_ENTER = 45;
    constexpr uint16_t LOW_EXIT = 50;

    constexpr uint16_t HIGH_ENTER = 105;
    constexpr uint16_t HIGH_EXIT = 100;

    // -----------------------------
    // NON-BLOCKING TIMERS
    // -----------------------------
    constexpr uint32_t DISPLAY_PERIOD_MS = 250;
    constexpr uint32_t DIAGNOSTIC_PERIOD_MS = 1000;
    constexpr uint32_t BUZZER_PERIOD_MS = 500;
}

#endif