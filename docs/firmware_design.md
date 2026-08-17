# Firmware Design Specification

## Heartbeat Monitor & Alert Embedded System

**Author:** SUJAL KUMAR SHAW
**MCU:** Arduino UNO / ATmega328P
**Language:** C/C++
**Framework:** Arduino
**Simulation:** Wokwi
**Input:** Potentiometer on A0
**LCD I2C Address:** 0x27
**OLED I2C Address:** 0x3C
**Serial Baud Rate:** 115200

---

# 1. Purpose

This document describes the firmware architecture and implementation strategy for the **Heartbeat Monitor & Alert Embedded System**.

The firmware is designed as a modular educational embedded-system prototype.

The current implementation uses a **potentiometer as a simulated BPM input**.

The architecture is intentionally modular so that the simulated input can later be replaced with a real pulse sensor.

The firmware separates the system into logical functions including:

* Input acquisition
* BPM conversion
* Heartbeat timing
* BPM measurement
* State classification
* Display management
* Alert management
* Serial diagnostics

This separation makes the firmware easier to understand, test, debug, and extend.

---

# 2. Functional Requirements

The firmware shall:

1. Read the analog potentiometer input.
2. Convert the ADC value into a simulated BPM.
3. Generate simulated heartbeat events.
4. Calculate BPM from heartbeat intervals.
5. Classify the BPM into a system state.
6. Control the green LED.
7. Control the red LED.
8. Control the buzzer.
9. Display system information on the LCD.
10. Display detailed information on the OLED.
11. Provide serial diagnostics.
12. Operate using non-blocking timing where practical.

---

# 3. Hardware Configuration

```text
Potentiometer SIG -> A0

LCD SDA -> A4
LCD SCL -> A5

OLED SDA -> A4
OLED SCL -> A5

Buzzer -> D8

Green LED -> D9

Red LED -> D10
```

### Pin Configuration Table

| Pin | Direction | Function                |
| --- | --------- | ----------------------- |
| A0  | INPUT     | Potentiometer ADC input |
| A4  | I2C       | SDA for LCD + OLED      |
| A5  | I2C       | SCL for LCD + OLED      |
| D8  | OUTPUT    | Buzzer                  |
| D9  | OUTPUT    | Green LED               |
| D10 | OUTPUT    | Red LED                 |

---

# 4. ADC Input Processing

The potentiometer provides a variable analog voltage to **A0**.

The Arduino UNO contains a **10-bit ADC**, producing a value between:

```text
0 - 1023
```

The firmware reads the ADC using:

```cpp
int adcValue = analogRead(A0);
```

### ADC Interpretation

```text
ADC = 0
    -> Minimum simulated BPM

ADC = 1023
    -> Maximum simulated BPM
```

The simulated BPM range is:

```text
40 - 140 BPM
```

---

# 5. ADC-to-BPM Conversion

The firmware converts the ADC value into a simulated BPM.

The mathematical relationship is:

```text
BPM = 40 + (ADC / 1023) × 100
```

### Approximate Values

|  ADC | Simulated BPM |
| ---: | ------------: |
|    0 |            40 |
|  269 |          ≈ 66 |
|  496 |          ≈ 88 |
|  765 |         ≈ 114 |
|  974 |         ≈ 135 |
| 1023 |           140 |

The final value is constrained to the supported range:

```text
40 <= BPM <= 140
```

---

# 6. Simulated Heartbeat Generation

Because the prototype does not use a physiological pulse sensor, heartbeat events are generated mathematically from the selected BPM.

The heartbeat interval is calculated using:

```text
interval_ms = 60000 / BPM
```

### Example

For:

```text
BPM = 60
```

the interval becomes:

```text
interval_ms = 60000 / 60
interval_ms = 1000 ms
```

For:

```text
BPM = 120
```

the interval becomes:

```text
interval_ms = 60000 / 120
interval_ms = 500 ms
```

---

# 7. Non-Blocking Timing

The firmware uses non-blocking timing where practical.

Instead of continuously blocking execution using long `delay()` calls, timing can be handled using:

```cpp
millis()
```

Conceptually:

```text
Current Time
     |
     v
Check elapsed time
     |
     +---- Interval reached? ---- YES ---> Generate heartbeat
     |
     NO
     |
     v
Continue main loop
```

This allows the firmware to continue performing other operations such as:

* Reading the potentiometer
* Updating displays
* Processing system state
* Controlling LEDs
* Controlling the buzzer
* Printing serial diagnostics

---

# 8. BPM Measurement

The firmware uses heartbeat intervals to calculate a measured BPM.

The basic relationship is:

```text
measured_BPM = 60000 / heartbeat_interval_ms
```

### Example

If the measured interval is:

```text
1000 ms
```

then:

```text
measured_BPM = 60000 / 1000
measured_BPM = 60 BPM
```

For:

```text
500 ms
```

the measured BPM is:

```text
120 BPM
```

The measured value can therefore be compared against the configured/simulated BPM.

---

# 9. BPM Classification

The firmware classifies the BPM into three primary operating states.

```text
BPM < 50
    -> LOW_ALERT

50 <= BPM <= 100
    -> NORMAL

BPM > 100
    -> HIGH_ALERT
```

### State Table

| BPM Range | State      |
| --------- | ---------- |
| 40–49     | LOW_ALERT  |
| 50–100    | NORMAL     |
| 101–140   | HIGH_ALERT |

These thresholds are intended for **software demonstration only**.

They are not medical diagnostic thresholds.

---

# 10. State Machine

The firmware uses a simple state-based architecture.

```text
                    +-----------+
                    |  WAITING  |
                    +-----+-----+
                          |
                          v
                    +-----------+
                    |   NORMAL  |
                    +-----+-----+
                          |
              +-----------+-----------+
              |                       |
              v                       v
       +-------------+         +-------------+
       | LOW_ALERT   |         | HIGH_ALERT  |
       +-------------+         +-------------+
```

The state is determined from the calculated BPM.

### State Definitions

#### WAITING

System is initialized and waiting for a valid heartbeat event.

```text
Green LED = OFF
Red LED   = OFF
Buzzer    = OFF
```

#### NORMAL

BPM is within the configured normal range.

```text
Green LED = ON
Red LED   = OFF
Buzzer    = OFF
```

#### LOW_ALERT

BPM is below the configured lower threshold.

```text
Green LED = OFF
Red LED   = ON
Buzzer    = Periodic
```

#### HIGH_ALERT

BPM is above the configured upper threshold.

```text
Green LED = OFF
Red LED   = ON
Buzzer    = Periodic
```

---

# 11. LED Control Logic

## 11.1 Green LED

The green LED is connected to:

```text
D9
```

It indicates the **NORMAL** state.

```text
NORMAL:
    Green LED = ON

LOW_ALERT:
    Green LED = OFF

HIGH_ALERT:
    Green LED = OFF
```

---

## 11.2 Red LED

The red LED is connected to:

```text
D10
```

It indicates an alert condition.

```text
NORMAL:
    Red LED = OFF

LOW_ALERT:
    Red LED = ON

HIGH_ALERT:
    Red LED = ON
```

---

# 12. Buzzer Control

The buzzer is connected to:

```text
D8
```

The buzzer is activated during alert conditions.

```text
NORMAL:
    Buzzer = OFF

LOW_ALERT:
    Buzzer = Periodic

HIGH_ALERT:
    Buzzer = Periodic
```

The buzzer behavior provides an audible indication that the system has entered an alert state.

---

# 13. LCD Display Management

The 16x2 LCD communicates with the Arduino through the I2C bus.

### LCD Configuration

```text
I2C Address = 0x27
```

### I2C Connections

```text
LCD SDA -> A4
LCD SCL -> A5
```

The LCD is intended to provide concise user-facing information such as:

```text
BPM: 75
STATE: NORMAL
```

During alert conditions:

```text
BPM: 40
STATE: LOW
```

or:

```text
BPM: 135
STATE: HIGH
```

The exact display formatting depends on the firmware implementation.

---

# 14. OLED Display Management

The SSD1306 OLED communicates using the same I2C bus.

### OLED Configuration

```text
I2C Address = 0x3C
```

### I2C Connections

```text
OLED SDA -> A4
OLED SCL -> A5
```

The OLED is intended to provide more detailed system information.

Possible information includes:

```text
HEART MONITOR

BPM: 88
ADC: 496

STATE:
NORMAL
```

The OLED therefore acts as a diagnostic/status display.

---

# 15. Shared I2C Architecture

Both displays use the same SDA and SCL lines.

```text
                 Arduino UNO
                     |
              +------+------+
              |             |
             A4            A5
             SDA           SCL
              |             |
        +-----+-------------+-----+
        |                         |
        v                         v
   +----------+              +----------+
   | LCD      |              | OLED     |
   | 0x27     |              | 0x3C     |
   +----------+              +----------+
```

The devices can share the bus because they have different I2C addresses.

```text
0x27 -> LCD
0x3C -> OLED
```

---

# 16. Serial Diagnostics

The firmware provides serial diagnostics at:

```text
115200 baud
```

Initialization:

```cpp
Serial.begin(115200);
```

Serial output can be used for:

* ADC monitoring
* BPM monitoring
* State verification
* Timing verification
* Debugging
* Simulation analysis

Example diagnostic output:

```text
ADC: 496
Set BPM: 88
Measured BPM: 88
State: NORMAL
```

Alert example:

```text
ADC: 974
Set BPM: 135
Measured BPM: 135
State: HIGH_ALERT
```

---

# 17. Main Firmware Processing Flow

The overall firmware processing sequence is:

```text
System Initialization
        |
        v
Initialize GPIO
        |
        v
Initialize Serial
        |
        v
Initialize I2C
        |
        v
Initialize LCD
        |
        v
Initialize OLED
        |
        v
Read Potentiometer
        |
        v
Read ADC
        |
        v
Convert ADC -> BPM
        |
        v
Calculate Heartbeat Interval
        |
        v
Generate Heartbeat Event
        |
        v
Calculate Measured BPM
        |
        v
Classify BPM
        |
        v
Update LEDs
        |
        v
Update Buzzer
        |
        v
Update LCD
        |
        v
Update OLED
        |
        v
Print Serial Diagnostics
        |
        v
Repeat Main Loop
```

---

# 18. Main Loop Architecture

The main firmware loop can be logically divided into processing blocks:

```text
loop()
 |
 +-- Read ADC
 |
 +-- Convert ADC to BPM
 |
 +-- Calculate heartbeat interval
 |
 +-- Check heartbeat timing
 |
 +-- Calculate measured BPM
 |
 +-- Classify system state
 |
 +-- Update outputs
 |
 +-- Update displays
 |
 +-- Print diagnostics
 |
 +-- Repeat
```

The architecture is designed to avoid unnecessary blocking so that multiple tasks can execute within the same main loop.

---

# 19. Firmware Module Structure

The firmware can be organized into logical modules/functions.

### Input Module

Responsible for reading the potentiometer.

```text
readADC()
```

### BPM Module

Responsible for converting ADC values to BPM.

```text
calculateSetBPM()
```

### Timing Module

Responsible for heartbeat timing.

```text
calculateBeatInterval()
checkHeartbeatTiming()
```

### Measurement Module

Responsible for calculating measured BPM.

```text
calculateMeasuredBPM()
```

### State Module

Responsible for BPM classification.

```text
classifyState()
```

### Alert Module

Responsible for LEDs and buzzer.

```text
updateAlerts()
```

### Display Module

Responsible for LCD and OLED output.

```text
updateLCD()
updateOLED()
```

### Diagnostics Module

Responsible for serial debugging.

```text
printDiagnostics()
```

---

# 20. Firmware Data Model

The firmware processes the following logical data:

| Variable       | Description                          |
| -------------- | ------------------------------------ |
| `adcValue`     | Raw ADC reading                      |
| `setBPM`       | BPM derived from potentiometer       |
| `beatInterval` | Expected heartbeat interval          |
| `measuredBPM`  | BPM calculated from heartbeat timing |
| `state`        | Current system state                 |
| `lastBeatTime` | Timestamp of previous heartbeat      |
| `currentTime`  | Current `millis()` timestamp         |

Logical relationship:

```text
ADC
 |
 v
setBPM
 |
 v
beatInterval
 |
 v
Heartbeat Event
 |
 v
measuredBPM
 |
 v
state
 |
 +----> LEDs
 |
 +----> Buzzer
 |
 +----> LCD
 |
 +----> OLED
 |
 +----> Serial
```

---

# 21. Output State Matrix

The expected firmware output behavior is:

| State      | Green LED | Red LED | Buzzer   | LCD/OLED         |
| ---------- | --------- | ------- | -------- | ---------------- |
| WAITING    | OFF       | OFF     | OFF      | Waiting status   |
| NORMAL     | ON        | OFF     | OFF      | BPM + NORMAL     |
| LOW_ALERT  | OFF       | ON      | Periodic | BPM + LOW ALERT  |
| HIGH_ALERT | OFF       | ON      | Periodic | BPM + HIGH ALERT |

---

# 22. Example Processing Scenarios

## Scenario 1: Low BPM

Input:

```text
ADC = 0
```

Converted value:

```text
Set BPM = 40
```

Classification:

```text
LOW_ALERT
```

Outputs:

```text
Green LED = OFF
Red LED   = ON
Buzzer    = Periodic
```

---

## Scenario 2: Normal BPM

Input:

```text
ADC = 496
```

Converted value:

```text
Set BPM ≈ 88
```

Classification:

```text
NORMAL
```

Outputs:

```text
Green LED = ON
Red LED   = OFF
Buzzer    = OFF
```

---

## Scenario 3: High BPM

Input:

```text
ADC = 974
```

Converted value:

```text
Set BPM ≈ 135
```

Classification:

```text
HIGH_ALERT
```

Outputs:

```text
Green LED = OFF
Red LED   = ON
Buzzer    = Periodic
```

---

# 23. Error Handling

The firmware should maintain safe output behavior during initialization or invalid conditions.

### Initialization

```text
Green LED = OFF
Red LED   = OFF
Buzzer    = OFF
```

### Sensor/Input Error

If an invalid input condition is detected:

```text
Green LED = OFF
Red LED   = OFF
Buzzer    = Optional
```

The system should also provide diagnostic information through the serial interface where appropriate.

---

# 24. Startup Sequence

The firmware startup sequence is:

```text
Power ON
   |
   v
Initialize GPIO
   |
   v
Turn OFF LEDs/Buzzer
   |
   v
Initialize Serial
   |
   v
Initialize I2C
   |
   v
Initialize LCD
   |
   v
Initialize OLED
   |
   v
Display Startup Information
   |
   v
Enter Main Loop
```

---

# 25. Testing Strategy

The firmware can be tested by changing the potentiometer position in Wokwi.

### Test Conditions

| Test                  | Expected BPM | Expected State |
| --------------------- | -----------: | -------------- |
| Minimum ADC           |           40 | LOW_ALERT      |
| Low-normal boundary   |           50 | NORMAL         |
| Mid-range             |           75 | NORMAL         |
| Upper-normal boundary |          100 | NORMAL         |
| High-alert boundary   |         101+ | HIGH_ALERT     |
| Maximum ADC           |          140 | HIGH_ALERT     |

The test should verify:

* ADC conversion
* BPM conversion
* Heartbeat timing
* Measured BPM
* State transitions
* LED behavior
* Buzzer behavior
* LCD output
* OLED output
* Serial diagnostics

---

# 26. Verification Checklist

```text
[ ] Potentiometer correctly read through A0
[ ] ADC value remains within 0-1023
[ ] BPM remains within 40-140
[ ] Heartbeat interval calculated correctly
[ ] Heartbeat events generated correctly
[ ] Measured BPM calculated correctly
[ ] LOW_ALERT classification verified
[ ] NORMAL classification verified
[ ] HIGH_ALERT classification verified
[ ] Green LED behavior verified
[ ] Red LED behavior verified
[ ] Buzzer behavior verified
[ ] LCD detected at 0x27
[ ] OLED detected at 0x3C
[ ] Serial communication verified at 115200 baud
[ ] Non-blocking timing verified
[ ] Wokwi simulation verified
```

---

# 27. Future Firmware Extension

The current potentiometer-based input can later be replaced with a real pulse sensor.

### Current Architecture

```text
Potentiometer
      |
      v
ADC
      |
      v
BPM Conversion
      |
      v
State Machine
```

### Future Architecture

```text
Pulse Sensor
      |
      v
Analog Front End
      |
      v
ADC
      |
      v
Signal Filtering
      |
      v
Peak Detection
      |
      v
BPM Calculation
      |
      v
State Machine
      |
      +----------------------+
      |                      |
      v                      v
Display Manager         Alert Manager
```

The display, alert, and state-management portions of the firmware can therefore be reused with minimal architectural changes.

---

# 28. Firmware Design Summary

The firmware follows a modular embedded-system architecture:

```text
                  +----------------------+
                  |   Potentiometer A0   |
                  +----------+-----------+
                             |
                             v
                    +----------------+
                    |   ADC Reader   |
                    +-------+--------+
                            |
                            v
                    +----------------+
                    |  BPM Converter |
                    +-------+--------+
                            |
                            v
                    +----------------+
                    | Timing / BPM   |
                    | Measurement    |
                    +-------+--------+
                            |
                            v
                    +----------------+
                    |  State Machine |
                    +-------+--------+
                            |
             +--------------+--------------+
             |              |              |
             v              v              v
       Display Manager  Alert Manager  Diagnostics
             |              |              |
        +----+----+    +----+----+         |
        |         |    |         |         |
        v         v    v         v         v
       LCD      OLED Green      Red      Serial
                      LED        LED
                                  |
                                  v
                               Buzzer
```

The design provides a clear separation between **input acquisition, signal processing, timing, state classification, user-interface output, alert generation, and diagnostics**.

This makes the project suitable for **embedded-systems learning, Wokwi simulation, firmware experimentation, GitHub documentation, and future migration to a real pulse-sensor-based implementation**.

> **Safety Disclaimer:** This firmware is an educational prototype and is not intended for medical diagnosis, clinical monitoring, emergency decision-making, or treatment decisions.
