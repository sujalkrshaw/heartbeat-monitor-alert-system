/*
  ============================================================
       HEARTBEAT MONITOR & ALERT SYSTEM
       MODULAR FIRMWARE
  ============================================================

  Platform:
    Arduino UNO / ATmega328P

  Simulation input:
    Potentiometer -> A0

  Outputs:
    D8  -> Buzzer
    D9  -> Green LED
    D10 -> Red LED

  I2C:
    A4 -> SDA
    A5 -> SCL

    LCD  -> 0x27
    OLED -> 0x3C

  Educational prototype.
  NOT a medical device.
*/

#include "../../src/config.h"

#include "../input/input.h"
#include "../bpm/bpm.h"
#include "../alerts/alerts.h"
#include "../display/display.h"
#include "../diagnostics/diagnostics.h"
#include "../system/state_machine.h"

#include <avr/wdt.h>


// ============================================================
// OBJECTS
// ============================================================

InputManager input(
    Config::POT_PIN
);

BpmEngine bpmEngine;

AlertManager alerts(
    Config::BUZZER_PIN,
    Config::GREEN_LED_PIN,
    Config::RED_LED_PIN
);

DisplayManager display;

Diagnostics diagnostics;

StateMachine stateMachine;


// ============================================================
// TIMERS
// ============================================================

uint32_t lastDisplay = 0;

uint32_t lastDiagnostic = 0;


// ============================================================
// VARIABLES
// ============================================================

uint16_t adcValue = 0;

uint16_t setBpm = 40;


// ============================================================
// SETUP
// ============================================================

void setup()
{
    // Serial
    diagnostics.begin();

    diagnostics.startup();


    // Input
    input.begin();


    // BPM engine
    bpmEngine.begin();


    // Alerts
    alerts.begin();


    // State machine
    stateMachine.begin();


    // Displays
    display.begin();


    // Watchdog
    wdt_enable(
        WDTO_2S
    );


    Serial.println(
        F("[INFO] LCD initialization complete")
    );

    Serial.println(
        F("[INFO] OLED initialization complete")
    );

    Serial.println(
        F("[INFO] Watchdog enabled")
    );

    Serial.println(
        F("[INFO] SYSTEM READY")
    );

    Serial.println();
}


// ============================================================
// MAIN LOOP
// ============================================================

void loop()
{
    uint32_t now = millis();


    // ----------------------------------------
    // Watchdog refresh
    // ----------------------------------------

    wdt_reset();


    // ----------------------------------------
    // Read potentiometer
    // ----------------------------------------

    adcValue =
        input.readRaw();


    // ----------------------------------------
    // Validate input
    // ----------------------------------------

    bool valid =
        input.valid(
            adcValue
        );


    // ----------------------------------------
    // Convert ADC -> simulated BPM
    // ----------------------------------------

    setBpm =
        bpmEngine.simulatedBpm(
            adcValue
        );


    // ----------------------------------------
    // BPM engine
    // ----------------------------------------

    bool newBeat =
        bpmEngine.update(
            now,
            setBpm
        );


    if (newBeat)
    {
        diagnostics.heartbeat(
            setBpm,
            bpmEngine.getBpm(),
            bpmEngine.getInterval()
        );
    }


    // ----------------------------------------
    // State machine
    // ----------------------------------------

    stateMachine.update(
        bpmEngine.getBpm(),
        valid
    );


    // ----------------------------------------
    // Alerts
    // ----------------------------------------

    alerts.update(
        stateMachine.getState(),
        now
    );


    // ----------------------------------------
    // Display task
    // ----------------------------------------

    if (
        (uint32_t)(
            now - lastDisplay
        ) >= Config::DISPLAY_PERIOD_MS
    )
    {
        lastDisplay = now;


        display.update(
            bpmEngine.getBpm(),
            setBpm,
            stateMachine.getState()
        );
    }


    // ----------------------------------------
    // Diagnostics task
    // ----------------------------------------

    if (
        (uint32_t)(
            now - lastDiagnostic
        ) >= Config::DIAGNOSTIC_PERIOD_MS
    )
    {
        lastDiagnostic = now;


        bool green =
            stateMachine.getState()
            == SystemState::NORMAL;


        bool red =
            stateMachine.getState()
            == SystemState::LOW_ALERT
            ||
            stateMachine.getState()
            == SystemState::HIGH_ALERT;


        diagnostics.status(
            adcValue,
            setBpm,
            bpmEngine.getBpm(),
            bpmEngine.getInterval(),
            stateMachine.getName(),
            green,
            red,
            alerts.buzzerActive()
        );
    }
}