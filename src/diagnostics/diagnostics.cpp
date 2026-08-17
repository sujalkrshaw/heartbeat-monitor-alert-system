#include "diagnostics.h"

void Diagnostics::begin()
{
    Serial.begin(115200);

    delay(100);

    Serial.println();
}

void Diagnostics::startup()
{
    Serial.println(
        F("========================================")
    );

    Serial.println(
        F(" HEARTBEAT MONITOR & ALERT SYSTEM")
    );

    Serial.println(
        F("========================================")
    );

    Serial.println(
        F("[INFO] Educational embedded prototype")
    );

    Serial.println(
        F("[INFO] NOT A MEDICAL DEVICE")
    );

    Serial.println(
        F("[INFO] MCU: Arduino UNO")
    );

    Serial.println(
        F("[INFO] Input: Potentiometer / A0")
    );

    Serial.println(
        F("[INFO] LCD: 0x27")
    );

    Serial.println(
        F("[INFO] OLED: 0x3C")
    );

    Serial.println(
        F("[INFO] System initializing...")
    );

    Serial.println();
}

void Diagnostics::heartbeat(
    uint16_t setBpm,
    uint16_t measuredBpm,
    uint32_t interval
)
{
    Serial.println(
        F("[HEARTBEAT]")
    );

    Serial.print(
        F("Set BPM      : ")
    );

    Serial.println(setBpm);


    Serial.print(
        F("Measured BPM : ")
    );

    Serial.println(measuredBpm);


    Serial.print(
        F("Interval     : ")
    );

    Serial.print(interval);

    Serial.println(
        F(" ms")
    );
}

void Diagnostics::status(
    uint16_t adc,
    uint16_t setBpm,
    uint16_t measuredBpm,
    uint32_t interval,
    const char* state,
    bool green,
    bool red,
    bool buzzer
)
{
    Serial.println();

    Serial.println(
        F("========== STATUS ==========")
    );


    Serial.print(
        F("ADC       : ")
    );

    Serial.println(adc);


    Serial.print(
        F("Set BPM   : ")
    );

    Serial.println(setBpm);


    Serial.print(
        F("BPM       : ")
    );

    Serial.println(measuredBpm);


    Serial.print(
        F("Interval  : ")
    );

    Serial.print(interval);

    Serial.println(
        F(" ms")
    );


    Serial.print(
        F("State     : ")
    );

    Serial.println(state);


    Serial.print(
        F("Green LED : ")
    );

    Serial.println(
        green ? "ON" : "OFF"
    );


    Serial.print(
        F("Red LED   : ")
    );

    Serial.println(
        red ? "ON" : "OFF"
    );


    Serial.print(
        F("Buzzer    : ")
    );

    Serial.println(
        buzzer ? "ON" : "OFF"
    );


    Serial.println(
        F("============================")
    );
}