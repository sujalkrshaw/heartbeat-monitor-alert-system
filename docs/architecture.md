# 🏗️ System Architecture

## Heartbeat Monitor & Alert Embedded System

**Platform:** Arduino UNO / ATmega328P
**Language:** C/C++
**Framework:** Arduino
**Simulation:** Wokwi
**Architecture:** Modular Embedded Firmware
**Input:** Potentiometer-based simulated BPM
**Communication:** I2C + UART/Serial

---

# 1. Architecture Overview

The **Heartbeat Monitor & Alert Embedded System** follows a modular embedded-system architecture designed to separate:

* Input acquisition
* BPM processing
* Timing and measurement
* State classification
* Alert control
* Display management
* Diagnostics

The overall architecture follows the embedded processing pipeline:

```text
INPUT
  ↓
PROCESSING
  ↓
DECISION
  ↓
OUTPUT
  ↓
DIAGNOSTICS
```

The design intentionally separates application logic from hardware-facing functionality so that the simulated potentiometer input can later be replaced with a real pulse-sensor interface.

---

# 2. High-Level System Architecture

```text
                         ┌─────────────────────┐
                         │    Potentiometer    │
                         │   Simulated Input   │
                         └──────────┬──────────┘
                                    │
                                    │ Analog
                                    ▼
                         ┌─────────────────────┐
                         │    Arduino UNO      │
                         │      ADC / A0       │
                         └──────────┬──────────┘
                                    │
                                    ▼
                         ┌─────────────────────┐
                         │    Input Module     │
                         │                     │
                         │ ADC Acquisition     │
                         └──────────┬──────────┘
                                    │
                                    ▼
                         ┌─────────────────────┐
                         │     BPM Engine      │
                         │                     │
                         │ ADC → BPM           │
                         │ Beat Interval       │
                         │ BPM Measurement     │
                         └──────────┬──────────┘
                                    │
                                    ▼
                         ┌─────────────────────┐
                         │    State Machine    │
                         │                     │
                         │ WAITING             │
                         │ NORMAL              │
                         │ LOW_ALERT           │
                         │ HIGH_ALERT          │
                         └──────────┬──────────┘
                                    │
                 ┌──────────────────┼──────────────────┐
                 │                  │                  │
                 ▼                  ▼                  ▼
       ┌─────────────────┐ ┌─────────────────┐ ┌─────────────────┐
       │ Display Manager │ │  Alert Manager  │ │   Diagnostics   │
       │                 │ │                 │ │                 │
       │ LCD             │ │ Green LED       │ │ Serial          │
       │ OLED            │ │ Red LED         │ │ Debug Output    │
       └────────┬────────┘ │ Buzzer          │ └─────────────────┘
                │          └─────────────────┘
         ┌──────┴──────┐
         ▼             ▼
      LCD 0x27     OLED 0x3C
```

---

# 3. Architectural Layers

The firmware can be understood as five logical layers.

```text
┌──────────────────────────────────────────┐
│              USER INTERFACE              │
│          LCD / OLED / Serial             │
├──────────────────────────────────────────┤
│              APPLICATION                 │
│        State Machine / Alerts             │
├──────────────────────────────────────────┤
│             SIGNAL PROCESSING             │
│       BPM Conversion / Measurement        │
├──────────────────────────────────────────┤
│            INPUT / TIMING                 │
│       ADC / Heartbeat Timing              │
├──────────────────────────────────────────┤
│             HARDWARE                     │
│       Arduino UNO / GPIO / I2C           │
└──────────────────────────────────────────┘
```

This separation provides a clearer boundary between hardware access and application behavior.

---

# 4. Hardware Layer

The hardware layer represents the physical peripherals connected to the Arduino UNO.

### Main Hardware

| Hardware      | Interface  | Function                    |
| ------------- | ---------- | --------------------------- |
| Potentiometer | ADC / A0   | Simulated BPM input         |
| LCD           | I2C        | User-facing status          |
| OLED          | I2C        | Detailed system information |
| Green LED     | GPIO / D9  | Normal indicator            |
| Red LED       | GPIO / D10 | Alert indicator             |
| Buzzer        | GPIO / D8  | Audible alert               |
| Arduino UNO   | MCU        | System controller           |

### Hardware Connections

```text
Potentiometer SIG → A0
LCD SDA           → A4
LCD SCL           → A5
OLED SDA          → A4
OLED SCL          → A5
Buzzer            → D8
Green LED         → D9
Red LED           → D10
```

The system uses a common ground between peripherals.

---

# 5. Input Layer

The input layer is responsible for acquiring the analog value from the potentiometer.

The Arduino UNO provides a 10-bit ADC:

```text
ADC Range:
0 - 1023
```

The input processing sequence is:

```text
Potentiometer
      ↓
Analog Voltage
      ↓
ADC / A0
      ↓
ADC Value
      ↓
BPM Conversion
```

The input module should expose the raw ADC value to the higher-level processing logic without embedding BPM classification inside the hardware-reading function.

This maintains separation of concerns.

---

# 6. BPM Processing Layer

The BPM engine converts the ADC value into a simulated BPM.

The configured simulated range is:

```text
40 - 140 BPM
```

The approximate conversion is:

```text
BPM = 40 + (ADC / 1023) × 100
```

### Example

```text
ADC = 0
    ↓
40 BPM
```

```text
ADC = 1023
    ↓
140 BPM
```

The BPM engine also calculates the simulated heartbeat interval:

```text
interval_ms = 60000 / BPM
```

### Processing Model

```text
ADC Value
    ↓
Set BPM
    ↓
Beat Interval
    ↓
Simulated Beat Event
    ↓
Measured BPM
```

---

# 7. Timing Architecture

Heartbeat generation uses elapsed-time processing rather than long blocking delays.

The firmware can use:

```cpp
millis()
```

to determine whether the next heartbeat event should occur.

Conceptually:

```text
             Current Time
                  │
                  ▼
          ┌───────────────┐
          │ Elapsed Time  │
          │   Check       │
          └───────┬───────┘
                  │
          ┌───────┴────────┐
          │                │
       Interval          Interval
       reached?          not reached
          │                │
         YES               NO
          │                │
          ▼                ▼
 Generate Beat        Continue Loop
          │
          ▼
 Calculate BPM
```

This prevents the heartbeat simulation from blocking other firmware operations.

---

# 8. Measurement Layer

The measurement layer calculates BPM from heartbeat timing.

The basic relationship is:

```text
Measured BPM = 60000 / Beat Interval
```

For example:

```text
Beat interval = 1000 ms

Measured BPM = 60000 / 1000
             = 60 BPM
```

This provides a distinction between:

```text
Set BPM
```

and:

```text
Measured BPM
```

The architecture therefore supports testing whether the timing logic correctly represents the configured simulated BPM.

---

# 9. State Machine Layer

The state machine is the central decision-making component.

The firmware classifies the BPM using the configured educational thresholds:

```text
BPM < 50
    ↓
LOW_ALERT

50 <= BPM <= 100
    ↓
NORMAL

BPM > 100
    ↓
HIGH_ALERT
```

The system also includes an initialization/waiting condition.

### State Model

```text
                       ┌───────────┐
                       │  WAITING  │
                       └─────┬─────┘
                             │
                             ▼
                       ┌───────────┐
                       │  NORMAL   │
                       └─────┬─────┘
                             │
                 ┌───────────┴───────────┐
                 │                       │
             BPM < 50               BPM > 100
                 │                       │
                 ▼                       ▼
          ┌─────────────┐         ┌─────────────┐
          │ LOW_ALERT   │         │ HIGH_ALERT  │
          └──────┬──────┘         └──────┬──────┘
                 │                       │
                 └───────────┬───────────┘
                             │
                             ▼
                       State Re-evaluation
```

### State Outputs

| State      | Green LED | Red LED | Buzzer   |
| ---------- | --------- | ------- | -------- |
| WAITING    | OFF       | OFF     | OFF      |
| NORMAL     | ON        | OFF     | OFF      |
| LOW_ALERT  | OFF       | ON      | Periodic |
| HIGH_ALERT | OFF       | ON      | Periodic |

---

# 10. Alert Layer

The alert manager converts the current system state into physical outputs.

### Normal State

```text
NORMAL
  │
  ├── Green LED → ON
  ├── Red LED   → OFF
  └── Buzzer    → OFF
```

### Low Alert

```text
LOW_ALERT
  │
  ├── Green LED → OFF
  ├── Red LED   → ON
  └── Buzzer    → Periodic
```

### High Alert

```text
HIGH_ALERT
  │
  ├── Green LED → OFF
  ├── Red LED   → ON
  └── Buzzer    → Periodic
```

The alert logic is separated from BPM calculation so that alert behavior can be modified without changing input processing.

---

# 11. Display Layer

The display manager handles two I2C peripherals:

```text
LCD  → 0x27
OLED → 0x3C
```

Both devices share:

```text
A4 → SDA
A5 → SCL
```

### LCD

The LCD provides compact user-facing information.

Example:

```text
BPM: 75
STATE: NORMAL
```

### OLED

The OLED can provide additional diagnostic information.

Example:

```text
HEART MONITOR

BPM: 88
ADC: 496

STATE:
NORMAL
```

The display layer is independent of the state-classification logic.

---

# 12. I2C Architecture

The system uses a shared I2C bus.

```text
                    Arduino UNO
                         │
               ┌─────────┴─────────┐
               │                   │
             A4/SDA              A5/SCL
               │                   │
       ┌───────┴───────────────────┴───────┐
       │                                     │
       ▼                                     ▼
 ┌────────────┐                       ┌────────────┐
 │ LCD        │                       │ OLED       │
 │ Address    │                       │ Address    │
 │ 0x27       │                       │ 0x3C       │
 └────────────┘                       └────────────┘
```

The unique device addresses allow both displays to operate on the same bus.

---

# 13. Diagnostics Layer

The diagnostics layer provides visibility into firmware behavior.

Serial communication is configured for:

```text
115200 baud
```

Typical diagnostic information can include:

```text
ADC value
Set BPM
Measured BPM
Beat interval
Current state
Output state
I2C initialization status
Display initialization status
```

Example:

```text
ADC: 496
Set BPM: 88
Measured BPM: 88
Interval: 681 ms
State: NORMAL
Green LED: ON
Red LED: OFF
Buzzer: OFF
```

Diagnostics are especially useful during Wokwi simulation and firmware debugging.

---

# 14. Module Responsibilities

The firmware architecture separates functionality into logical modules.

| Module        | Responsibility                                |
| ------------- | --------------------------------------------- |
| `input`       | ADC acquisition                               |
| `bpm`         | BPM conversion and timing/measurement logic   |
| `system`      | State-machine logic                           |
| `alerts`      | LED and buzzer control                        |
| `display`     | LCD and OLED management                       |
| `diagnostics` | Serial/debug output                           |
| `main`        | System initialization and main execution flow |

### Logical Dependency

```text
main
 │
 ├── input
 │
 ├── bpm
 │
 ├── system
 │
 ├── alerts
 │
 ├── display
 │
 └── diagnostics
```

The main application coordinates the modules rather than implementing every hardware operation directly.

---

# 15. Data Flow

The complete data flow is:

```text
┌─────────────────┐
│  Potentiometer  │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│   ADC / A0      │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│ Raw ADC Value   │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│  BPM Conversion │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│    Set BPM      │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│ Beat Interval   │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│ Heartbeat Event │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│ Measured BPM    │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│ State Machine   │
└────────┬────────┘
         │
    ┌────┼────┐
    │    │    │
    ▼    ▼    ▼
  LCD  OLED Alerts
         │
         ▼
     Diagnostics
```

---

# 16. Control Flow

The firmware's main control flow can be represented as:

```text
                    START
                      │
                      ▼
             Initialize Hardware
                      │
                      ▼
              Initialize Serial
                      │
                      ▼
                 Initialize I2C
                      │
                      ▼
              Initialize Displays
                      │
                      ▼
                 Main Loop
                      │
                      ▼
                 Read ADC
                      │
                      ▼
                Calculate BPM
                      │
                      ▼
             Calculate Interval
                      │
                      ▼
              Check Beat Timing
                      │
                      ▼
             Calculate Measurement
                      │
                      ▼
              Classify State
                      │
          ┌───────────┼───────────┐
          │           │           │
          ▼           ▼           ▼
       Displays     Alerts    Diagnostics
          │           │           │
          └───────────┼───────────┘
                      │
                      ▼
                 Main Loop
                      │
                      └───────────────► Repeat
```

---

# 17. Separation of Concerns

A key architectural principle is **separation of concerns**.

The system avoids placing unrelated responsibilities into a single function.

### Input

Responsible for:

```text
Reading ADC
```

### BPM Engine

Responsible for:

```text
ADC → BPM
BPM → Interval
Interval → Measured BPM
```

### State Machine

Responsible for:

```text
BPM → System State
```

### Alert Manager

Responsible for:

```text
System State → LEDs/Buzzer
```

### Display Manager

Responsible for:

```text
System Data → LCD/OLED
```

### Diagnostics

Responsible for:

```text
System Data → Serial Monitor
```

This architecture improves maintainability and makes individual components easier to test.

---

# 18. Hardware Abstraction

The architecture separates hardware-facing operations from application-level decisions.

For example:

```text
Application Logic
      │
      ▼
State = HIGH_ALERT
      │
      ▼
Alert Manager
      │
      ▼
Digital Output
      │
      ▼
Red LED / Buzzer
```

The state machine does not need to know the electrical implementation of the LED.

Similarly:

```text
Application Logic
      │
      ▼
Display Data
      │
      ▼
Display Manager
      │
      ▼
I2C
      │
 ┌────┴────┐
 ▼         ▼
LCD       OLED
```

This makes hardware changes easier to manage.

---

# 19. Error Handling Architecture

The architecture provides locations where abnormal conditions can be handled.

Potential conditions include:

```text
I2C device unavailable
        │
        ▼
Display initialization failure
        │
        ▼
Diagnostic output
```

Future pulse-sensor integration can introduce:

```text
Invalid Sensor Signal
        │
        ▼
Signal Quality Check
        │
        ▼
SENSOR_ERROR
```

The current potentiometer implementation cannot detect physiological sensor faults because the potentiometer is only a simulated input.

---

# 20. Timing and Responsiveness

The architecture prioritizes non-blocking execution.

Instead of:

```text
delay()
  ↓
Wait
  ↓
Continue
```

the firmware can use:

```text
millis()
  ↓
Check elapsed time
  ↓
Perform task when due
  ↓
Continue processing
```

This allows the controller to handle multiple activities during the same execution cycle:

```text
ADC Reading
    +
Heartbeat Timing
    +
Display Updates
    +
Alert Control
    +
Serial Diagnostics
```

---

# 21. Testing Architecture

The architecture supports testing at multiple levels.

## Input Testing

Verify:

```text
ADC = 0
ADC = 1023
```

## BPM Testing

Verify:

```text
40 BPM
50 BPM
75 BPM
100 BPM
140 BPM
```

## State Testing

Verify:

```text
49 BPM  → LOW_ALERT
50 BPM  → NORMAL
100 BPM → NORMAL
101 BPM → HIGH_ALERT
```

## Peripheral Testing

Verify:

```text
LCD → 0x27
OLED → 0x3C
```

## Output Testing

Verify:

```text
NORMAL
   → Green LED ON

LOW_ALERT
   → Red LED ON + Buzzer

HIGH_ALERT
   → Red LED ON + Buzzer
```

---

# 22. Simulation Architecture

Wokwi provides a simulated hardware environment for validating the architecture.

```text
                WOKWI
                  │
       ┌──────────┴──────────┐
       │                     │
   Hardware               Firmware
       │                     │
       ▼                     ▼
 Arduino UNO          C/C++ Application
 Potentiometer              │
 LCD                        │
 OLED                       │
 LEDs                       │
 Buzzer                     │
       │                     │
       └──────────┬──────────┘
                  ▼
           System Behavior
                  │
       ┌──────────┼──────────┐
       ▼          ▼          ▼
     Display    Alerts    Serial
```

The simulation enables repeatable testing without requiring a physical pulse sensor.

---

# 23. Repository-to-Architecture Mapping

The repository structure reflects the logical architecture.

```text
src/
│
├── main/
│   └── main.ino
│
├── input/
│   ├── input.cpp
│   └── input.h
│
├── bpm/
│   ├── bpm.cpp
│   └── bpm.h
│
├── alerts/
│   ├── alerts.cpp
│   └── alerts.h
│
├── display/
│   ├── display.cpp
│   └── display.h
│
├── diagnostics/
│   ├── diagnostics.cpp
│   └── diagnostics.h
│
└── system/
    ├── state_machine.cpp
    └── state_machine.h
```

### Mapping

```text
main
  ↓
System Coordinator

input
  ↓
ADC Acquisition

bpm
  ↓
BPM + Timing

system
  ↓
State Machine

alerts
  ↓
LED + Buzzer

display
  ↓
LCD + OLED

diagnostics
  ↓
Serial Debugging
```

---

# 24. Future Architecture

The current architecture is designed to support migration from simulated input to a real pulse sensor.

## Current Version

```text
Potentiometer
      ↓
ADC
      ↓
BPM Conversion
      ↓
State Machine
      ↓
Displays + Alerts
```

## Future Version

```text
                 ┌─────────────────┐
                 │   Pulse Sensor  │
                 └────────┬────────┘
                          │
                          ▼
                 ┌─────────────────┐
                 │ Analog Front End│
                 └────────┬────────┘
                          │
                          ▼
                 ┌─────────────────┐
                 │       ADC       │
                 └────────┬────────┘
                          │
                          ▼
                 ┌─────────────────┐
                 │ Digital Filter  │
                 └────────┬────────┘
                          │
                          ▼
                 ┌─────────────────┐
                 │ Peak Detection  │
                 └────────┬────────┘
                          │
                          ▼
                 ┌─────────────────┐
                 │   BPM Engine    │
                 └────────┬────────┘
                          │
                          ▼
                 ┌─────────────────┐
                 │  State Machine  │
                 └────────┬────────┘
                          │
             ┌────────────┼────────────┐
             ▼            ▼            ▼
          Display       Alerts      Diagnostics
```

The display, alert, state-management, and diagnostic architecture can remain largely unchanged.

---

# 25. Potential Connected Architecture

A future version could migrate to an ESP32 for connectivity.

```text
Pulse Sensor
     ↓
Signal Processing
     ↓
BPM Engine
     ↓
State Machine
     ↓
ESP32
     │
     ├──────────────► LCD / OLED
     │
     ├──────────────► LEDs / Buzzer
     │
     ├──────────────► Serial
     │
     └──────────────► Wi-Fi / Bluetooth
                           │
                           ▼
                     MQTT / Backend
                           │
                           ▼
                     Web Dashboard
```

This is a future architectural direction and is **not part of the current implementation**.

---

# 26. Key Architectural Decisions

| Decision           | Selected Approach | Reason                                 |
| ------------------ | ----------------- | -------------------------------------- |
| Input              | Potentiometer     | Deterministic simulation               |
| MCU                | Arduino UNO       | Simple, accessible embedded platform   |
| Display bus        | I2C               | Reduced GPIO usage                     |
| Displays           | LCD + OLED        | User + diagnostic information          |
| Timing             | `millis()`        | Non-blocking execution                 |
| Decision logic     | State machine     | Deterministic state transitions        |
| Diagnostics        | Serial            | Simple debugging interface             |
| Simulation         | Wokwi             | Reproducible hardware/software testing |
| Firmware structure | Modular           | Maintainability and extensibility      |

---

# 27. Architectural Benefits

The selected architecture provides several engineering benefits.

### 🧩 Modularity

Each subsystem has a defined responsibility.

### 🔧 Maintainability

Hardware-specific changes can be isolated within their respective modules.

### 🧪 Testability

Input, timing, state transitions, and outputs can be tested independently.

### 📈 Extensibility

The simulated input can be replaced with a real sensor without redesigning the entire application.

### 🐛 Debuggability

Serial diagnostics provide visibility into internal firmware behavior.

### 🔌 Hardware Reusability

The state, alert, and display architecture can be reused with different input hardware.

### 🚀 Scalability

The architecture provides a foundation for future sensor processing, connectivity, and data logging.

---

# 28. Architecture Summary

The system follows a modular embedded architecture:

```text
                    INPUT
                      │
                      ▼
                 ADC / A0
                      │
                      ▼
               INPUT MODULE
                      │
                      ▼
                 BPM ENGINE
                      │
             ┌────────┴────────┐
             │                 │
             ▼                 ▼
       Beat Timing        BPM Measurement
             │                 │
             └────────┬────────┘
                      ▼
                STATE MACHINE
                      │
          ┌───────────┼───────────┐
          │           │           │
          ▼           ▼           ▼
       DISPLAY      ALERTS    DIAGNOSTICS
          │           │           │
       ┌──┴──┐    ┌───┼────┐      │
       ▼     ▼    ▼   ▼    ▼      ▼
      LCD   OLED Green Red Buzzer Serial
```

The architecture establishes a clear separation between:

**Hardware → Input → Processing → Decision → Output → Diagnostics**

This provides a structured foundation for embedded firmware development while keeping the current implementation simple enough for educational simulation and testing.

> ⚠️ **Safety Disclaimer:** This architecture describes an educational prototype. It is not intended for medical diagnosis, clinical monitoring, emergency decision-making, or treatment decisions.
