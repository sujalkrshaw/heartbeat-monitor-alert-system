# 🚀 Heartbeat Monitor & Alert Embedded System

> 🫀 A modular Arduino UNO embedded-system prototype that simulates heartbeat monitoring, converts analog input into BPM, classifies system states, and provides real-time visual, audible, display, and serial alerts.

![Platform](https://img.shields.io/badge/Platform-Arduino%20UNO-blue)
![Language](https://img.shields.io/badge/Language-C%2FC%2B%2B-orange)
![Framework](https://img.shields.io/badge/Framework-Arduino-green)
![Simulation](https://img.shields.io/badge/Simulation-Wokwi-brightgreen)
![Interface](https://img.shields.io/badge/Interface-I2C-purple)
![Architecture](https://img.shields.io/badge/Architecture-Modular%20Firmware-blueviolet)
![Status](https://img.shields.io/badge/Status-Educational%20Prototype-yellow)
![License](https://img.shields.io/badge/License-MIT-yellow)

---

## 📌 Project Overview

The **Heartbeat Monitor & Alert Embedded System** is a modular embedded-systems prototype developed using an **Arduino UNO / ATmega328P**.

The system demonstrates a complete embedded processing pipeline:

```text
Analog Input
     ↓
ADC Acquisition
     ↓
BPM Conversion
     ↓
Heartbeat Timing
     ↓
BPM Measurement
     ↓
State Classification
     ↓
Display + Alert + Diagnostics
```

Instead of using a physical pulse sensor, the prototype uses a **potentiometer connected to A0** to generate a controllable simulated BPM value in the approximate range:

```text
40 - 140 BPM
```

The firmware classifies the simulated BPM into:

```text
LOW_ALERT
NORMAL
HIGH_ALERT
```

The system communicates the current condition through:

* 🖥️ 16x2 I2C LCD
* 📟 SSD1306 I2C OLED
* 🟢 Green LED
* 🔴 Red LED
* 🔔 Buzzer
* 🖥️ Serial diagnostics

> ⚠️ **Important:** This is an educational embedded-systems prototype and is **not a medical device**.

---

# 🎯 Problem Statement

Embedded monitoring systems must continuously acquire input data, process that data, determine the current operating condition, and generate an appropriate response without unnecessarily blocking the system.

A heartbeat-monitoring concept is useful for demonstrating this architecture because it combines:

* 📥 Input acquisition
* 📊 Data processing
* ⏱️ Timing
* 🧠 State classification
* 🖥️ Human-machine interface
* 🚨 Alert generation
* 🐛 Diagnostics

The engineering flow is:

```text
INPUT → PROCESSING → DECISION → OUTPUT → MONITORING
```

### ❌ Basic Approach

A simple Arduino implementation often places all logic inside one large `loop()` function.

This can result in firmware that is:

* Difficult to maintain
* Difficult to test
* Difficult to debug
* Difficult to extend
* Tightly coupled to hardware

### ✅ Proposed Approach

This project uses a modular firmware architecture that separates:

```text
Input
  ↓
BPM Processing
  ↓
Timing / Measurement
  ↓
State Machine
  ↓
Alerts + Displays + Diagnostics
```

This makes the simulated input easier to replace with a real pulse-sensor interface in a future hardware revision.

---

# 💡 Objectives

The project objectives are:

1. 📥 Read analog input using the Arduino UNO ADC.
2. 📊 Convert ADC values into a simulated BPM.
3. ❤️ Generate simulated heartbeat events.
4. ⏱️ Calculate heartbeat intervals.
5. 📈 Calculate measured BPM.
6. 🧠 Classify BPM into LOW, NORMAL, and HIGH states.
7. 🟢 Control the normal-state LED.
8. 🔴 Control the alert-state LED.
9. 🔔 Generate audible alert notifications.
10. 🖥️ Display system information on LCD and OLED.
11. ⏱️ Implement non-blocking timing using `millis()`.
12. 🐛 Provide serial diagnostics.
13. 🧪 Validate the system using Wokwi simulation.
14. 🧩 Maintain a modular firmware architecture for future expansion.

---

# 🏗️ System Architecture

```text
                         ┌─────────────────┐
                         │  Potentiometer  │
                         │  Simulated BPM  │
                         └────────┬────────┘
                                  │
                                  │ Analog
                                  ▼
                         ┌─────────────────┐
                         │   Arduino UNO   │
                         │    ADC / A0     │
                         └────────┬────────┘
                                  │
                                  ▼
                         ┌─────────────────┐
                         │   Input Module  │
                         └────────┬────────┘
                                  │
                                  ▼
                         ┌─────────────────┐
                         │    BPM Engine   │
                         └────────┬────────┘
                                  │
                                  ▼
                         ┌─────────────────┐
                         │  State Machine  │
                         └────────┬────────┘
                                  │
                  ┌───────────────┼───────────────┐
                  │               │               │
                  ▼               ▼               ▼
          ┌─────────────┐ ┌─────────────┐ ┌──────────────┐
          │   Display   │ │   Alerts    │ │ Diagnostics  │
          │   Manager   │ │   Manager    │ │    Module    │
          └──────┬──────┘ └──────┬──────┘ └───────┬──────┘
                 │               │                │
            ┌────┴────┐     ┌────┼────┐           │
            ▼         ▼     ▼    ▼    ▼           ▼
           LCD       OLED  Green Red Buzzer     Serial
                          LED  LED
```

---

# 🔄 System Workflow

```text
Power ON
   ↓
Initialize GPIO
   ↓
Initialize Serial
   ↓
Initialize I2C
   ↓
Initialize LCD
   ↓
Initialize OLED
   ↓
Read Potentiometer
   ↓
ADC Sampling
   ↓
ADC → BPM Conversion
   ↓
Calculate Beat Interval
   ↓
Generate Simulated Heartbeat
   ↓
Calculate Measured BPM
   ↓
Classify System State
   ↓
Update LEDs / Buzzer
   ↓
Update LCD / OLED
   ↓
Serial Diagnostics
   ↓
Repeat
```

### Processing Sequence

1. Arduino initializes GPIO, Serial, I2C, LCD, OLED, and firmware modules.
2. The potentiometer voltage is sampled through ADC channel A0.
3. The 10-bit ADC value is converted into a simulated BPM.
4. The BPM is constrained to the configured range.
5. A heartbeat interval is calculated.
6. Simulated heartbeat events are generated using non-blocking timing.
7. Measured BPM is calculated from heartbeat intervals.
8. The state machine determines the current operating state.
9. LEDs and buzzer are updated.
10. LCD and OLED information is refreshed.
11. Serial diagnostics report system information.
12. The process repeats continuously.

---

# 🔧 Hardware Components

| Component     | Specification            | Purpose                 |
| ------------- | ------------------------ | ----------------------- |
| Arduino UNO   | ATmega328P               | Main microcontroller    |
| Potentiometer | Analog variable resistor | Simulated BPM input     |
| 16x2 LCD      | I2C, `0x27`              | Compact status display  |
| SSD1306 OLED  | I2C, `0x3C`              | Detailed status display |
| Green LED     | 5 mm + 220 Ω             | Normal indicator        |
| Red LED       | 5 mm + 220 Ω             | Alert indicator         |
| Buzzer        | 5 V simulation buzzer    | Audible alert           |
| Jumper wires  | As required              | Electrical connections  |

---

# 🔌 Pin Configuration

| Device        | Pin      | Arduino Pin       | Function         |
| ------------- | -------- | ----------------- | ---------------- |
| Potentiometer | SIG      | A0                | Analog BPM input |
| Potentiometer | VCC      | 5V                | Power            |
| Potentiometer | GND      | GND               | Ground           |
| LCD           | SDA      | A4                | I2C data         |
| LCD           | SCL      | A5                | I2C clock        |
| OLED          | SDA      | A4                | I2C data         |
| OLED          | SCL      | A5                | I2C clock        |
| Green LED     | Anode    | D9 through 220 Ω  | Normal indicator |
| Red LED       | Anode    | D10 through 220 Ω | Alert indicator  |
| Buzzer        | Positive | D8                | Audible alert    |
| LEDs/Buzzer   | GND      | GND               | Common ground    |

> ⚡ **Electrical note:** Each LED uses a current-limiting resistor. GPIO current limits and power requirements should be verified before physical deployment.

---

# 📐 I2C Architecture

Both displays share the Arduino UNO I2C bus.

```text
                    Arduino UNO
                         │
                ┌────────┴────────┐
                │                 │
              A4 / SDA          A5 / SCL
                │                 │
        ┌───────┴─────────────────┴───────┐
        │                                   │
        ▼                                   ▼
   ┌───────────┐                       ┌───────────┐
   │ LCD 0x27  │                       │ OLED 0x3C │
   └───────────┘                       └───────────┘
```

### I2C Addresses

```text
0x27 → 16x2 LCD
0x3C → SSD1306 OLED
```

An I2C scanner was used during development to verify both peripherals.

Expected result:

```text
I2C device found at 0x27
I2C device found at 0x3C

Devices found: 2
```

---

# 💻 Software Stack

### Firmware

* C
* C++
* Arduino Framework
* Arduino UNO / ATmega328P
* Modular firmware architecture
* `millis()` based non-blocking timing

### Libraries

* `Wire`
* `LiquidCrystal_I2C`
* `Adafruit GFX Library`
* `Adafruit SSD1306`

### Communication

* I2C
* UART / Serial

### Development Tools

* Arduino IDE
* Wokwi
* Git
* GitHub

> 📡 **Wireless communication is not currently implemented.**

> ☁️ **No cloud/backend service is currently implemented.**

This is intentionally a standalone embedded prototype.

---

# 🧠 Core Engineering Concepts

This project demonstrates practical concepts in:

### Embedded Systems

* ADC acquisition
* GPIO control
* I2C communication
* UART/Serial communication
* Peripheral interfacing
* Timing management

### Firmware Engineering

* C/C++ programming
* Modular architecture
* State-machine design
* Non-blocking scheduling
* Input processing
* Output control
* Error handling

### Engineering Validation

* Boundary testing
* State-transition testing
* I2C verification
* Simulation-based testing
* Reproducible test data
* Serial diagnostics

### Software Engineering

* Separation of concerns
* Maintainable code structure
* Git version control
* Technical documentation
* Reproducible simulation

---

# ⚙️ Key Features

## Core Features

* 🎛️ Potentiometer-based simulated BPM input
* 📊 ADC-to-BPM conversion
* ❤️ Simulated heartbeat timing
* 📈 BPM measurement
* 🚦 LOW/NORMAL/HIGH state classification
* 🖥️ 16x2 LCD status display
* 📟 SSD1306 OLED status display
* 🟢 Normal-state LED indication
* 🔴 Alert-state LED indication
* 🔔 Audible buzzer alerts
* 🖥️ Serial diagnostics

## Firmware Features

* 🧩 Modular C/C++ architecture
* 🧠 State-machine based control
* ⏱️ Non-blocking timing using `millis()`
* 📦 Separation of input, BPM, display, alert, and diagnostic logic
* 📡 I2C device verification
* 🧪 Reproducible Wokwi simulation

## Reliability-Oriented Features

* Input range constraints
* Explicit state handling
* Threshold boundary testing
* Display initialization checking
* Diagnostic logging
* Hardware/application separation

---

# 🧮 BPM Processing

The simulated BPM is derived from the Arduino UNO's 10-bit ADC.

ADC range:

```text
0 - 1023
```

Simulated BPM range:

```text
40 - 140 BPM
```

Approximate conversion:

```text
BPM = 40 + (ADC / 1023) × 100
```

### Example Values

|  ADC | Approx. BPM |
| ---: | ----------: |
|    0 |          40 |
|  269 |          66 |
|  496 |          88 |
|  765 |         114 |
|  974 |         135 |
| 1023 |         140 |

Heartbeat interval:

```text
interval_ms = 60000 / BPM
```

Examples:

| BPM | Interval |
| --: | -------: |
|  40 |  1500 ms |
|  60 |  1000 ms |
|  75 |   800 ms |
| 100 |   600 ms |
| 140 |  ≈428 ms |

---

# 🚦 State Machine

The firmware uses the following educational thresholds:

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

### State Output Matrix

| State      | Green LED | Red LED | Buzzer   |
| ---------- | --------- | ------- | -------- |
| WAITING    | OFF       | OFF     | OFF      |
| NORMAL     | ON        | OFF     | OFF      |
| LOW_ALERT  | OFF       | ON      | Periodic |
| HIGH_ALERT | OFF       | ON      | Periodic |

> ⚠️ These thresholds are **software demonstration values only** and must not be interpreted as medical diagnostic thresholds.

---

# 🧩 Design Decisions & Trade-offs

## 1. Potentiometer Instead of Pulse Sensor

**Chosen:** Potentiometer

**Reason:**
Provides a deterministic and controllable analog input for software testing.

**Alternative:**
Real pulse sensor.

**Trade-off:**
The potentiometer enables repeatable testing but does not represent an actual physiological heartbeat waveform.

---

## 2. Arduino UNO

**Chosen:** Arduino UNO / ATmega328P

**Reason:**

* Accessible ADC
* Sufficient GPIO for the prototype
* Native I2C support
* Simple development environment
* Strong educational ecosystem

**Alternative:**

* ESP32
* STM32
* RP2040

**Trade-off:**
The UNO has significantly lower RAM, flash, processing capability, and connectivity than modern MCUs.

---

## 3. I2C Displays

**Chosen:** I2C LCD + SSD1306 OLED

Both displays share the same two-wire bus.

```text
LCD  → 0x27
OLED → 0x3C
```

**Trade-off:**
I2C reduces GPIO requirements but introduces bus and device-address dependencies.

---

## 4. `millis()` Timing

**Chosen:** Non-blocking `millis()` based timing.

**Reason:**
The system needs to process input, timing, displays, alerts, and diagnostics without long blocking delays.

**Alternative:**
`delay()` based timing.

**Trade-off:**
`millis()` requires timestamp/state management but provides a more responsive firmware architecture.

---

# 🧪 Testing & Validation

Testing was performed primarily using the **Wokwi simulation environment**.

Validation covered:

* ADC response
* BPM mapping
* Heartbeat interval calculation
* I2C device detection
* LCD operation
* OLED operation
* LED state transitions
* Buzzer behavior
* Serial diagnostics
* BPM threshold boundaries
* State-machine transitions

## Test Cases

| Test                | Expected Result | Result       | Status |
| ------------------- | --------------- | ------------ | ------ |
| ADC = 0             | BPM ≈ 40        | BPM ≈ 40     | ✅      |
| ADC = 1023          | BPM ≈ 140       | BPM ≈ 140    | ✅      |
| BPM = 49            | LOW_ALERT       | LOW_ALERT    | ✅      |
| BPM = 50            | NORMAL          | NORMAL       | ✅      |
| BPM = 100           | NORMAL          | NORMAL       | ✅      |
| BPM = 101           | HIGH_ALERT      | HIGH_ALERT   | ✅      |
| BPM = 75            | Green LED ON    | Green LED ON | ✅      |
| BPM > 100           | Red LED ON      | Red LED ON   | ✅      |
| I2C scan            | 0x27, 0x3C      | 0x27, 0x3C   | ✅      |
| OLED initialization | OLED detected   | Verified     | ✅      |

---

# 📊 Performance / Results

| Metric              | Result      | Method                 |
| ------------------- | ----------- | ---------------------- |
| ADC resolution      | 10-bit      | Arduino UNO ADC        |
| ADC range           | 0–1023      | `analogRead(A0)`       |
| Simulated BPM range | ~40–140 BPM | ADC mapping            |
| LCD address         | 0x27        | I2C scanner            |
| OLED address        | 0x3C        | I2C scanner            |
| 40 BPM interval     | 1500 ms     | 60000 / BPM            |
| 60 BPM interval     | 1000 ms     | 60000 / BPM            |
| 100 BPM interval    | 600 ms      | 60000 / BPM            |
| 140 BPM interval    | ~428 ms     | 60000 / BPM            |
| Serial baud rate    | 115200      | Firmware configuration |

> 📊 These values describe the simulated educational system and are not measurements of human physiological performance.

---

# 🐛 Engineering Challenges & Solutions

## Challenge 1 — Multiple I2C Devices

### Problem

The LCD and OLED needed to communicate using the same Arduino I2C pins.

### Investigation

An I2C scanner was used to identify connected devices.

### Solution

Both peripherals were placed on the same I2C bus using unique addresses:

```text
LCD  → 0x27
OLED → 0x3C
```

### Result

```text
A4 → SDA
A5 → SCL
```

Both displays can operate on the same bus.

---

## Challenge 2 — Non-Blocking Heartbeat Timing

### Problem

Long `delay()` calls would prevent responsive updates.

### Root Cause

Blocking delays stop the main application loop.

### Solution

Heartbeat timing uses `millis()` and elapsed-time comparisons.

### Result

The firmware can process multiple activities without long blocking delays.

---

## Challenge 3 — BPM State Boundaries

### Problem

The system needed deterministic LOW, NORMAL, and HIGH classification.

### Root Cause

Threshold boundaries can produce off-by-one classification errors.

### Solution

Explicit boundary tests:

```text
49 BPM  → LOW_ALERT
50 BPM  → NORMAL
100 BPM → NORMAL
101 BPM → HIGH_ALERT
```

### Result

State transitions are deterministic and testable.

---

# 🧯 Failure Handling

## Invalid Input

ADC-to-BPM conversion is constrained to the configured range.

## Display Initialization

Display initialization is checked during startup.

Example diagnostics:

```text
OLED OK
```

or:

```text
ERROR: OLED initialization failed!
```

## I2C Verification

Expected peripherals can be verified through an I2C scanner:

```text
0x27 → LCD
0x3C → OLED
```

## Future Sensor Failure

The firmware architecture reserves a `SENSOR_ERROR` state for future integration with a real pulse sensor.

> ⚠️ The current potentiometer simulation cannot detect physiological sensor-contact or pulse-signal failures because it is not a real pulse sensor.

---

# 📷 Hardware / Prototype

This section provides visual evidence of the implemented circuit and simulated operating states.

## 🔌 Circuit

![Heartbeat Monitor Circuit](circuit_diagram/circuit.png)

**Circuit file:** `circuit_diagram/circuit.png`

Detailed wiring documentation:

**`circuit_diagram/wiring.md`**

---

## 🟢 Normal State

![Normal State](screenshots/normal_state.png)

Expected behavior:

```text
State      : NORMAL
Green LED  : ON
Red LED    : OFF
Buzzer     : OFF
```

---

## 🔴 Low Alert

![Low Alert State](screenshots/low_alert.png)

Expected behavior:

```text
State      : LOW_ALERT
Green LED  : OFF
Red LED    : ON
Buzzer     : Periodic
```

---

## 🚨 High Alert

![High Alert State](screenshots/high_alert.png)

Expected behavior:

```text
State      : HIGH_ALERT
Green LED  : OFF
Red LED    : ON
Buzzer     : Periodic
```

---

# 🎥 Interactive Wokwi Simulation

The complete circuit and firmware are available as an interactive Wokwi simulation.

### ▶️ Open the Live Simulation

**Wokwi Project:**
https://wokwi.com/projects/472535502482906113

The interactive simulation allows the project to be independently inspected and reproduced.

You can:

* 🔌 Inspect the complete circuit
* 🎛️ Adjust the potentiometer
* 📊 Change the simulated BPM
* 🟢 Observe NORMAL operation
* 🔴 Trigger LOW_ALERT
* 🚨 Trigger HIGH_ALERT
* 🖥️ Observe LCD output
* 📟 Observe OLED output
* 💡 Observe LED transitions
* 🔔 Observe buzzer behavior
* 🖥️ Inspect serial diagnostics

> 🧪 **Reproducibility:** The Wokwi simulation provides an interactive environment for reproducing the documented embedded-system behavior.

---

# 🧪 Simulation Evidence

```text
                         WOKWI SIMULATION
                                │
                                ▼
                       ┌─────────────────┐
                       │   Arduino UNO   │
                       └────────┬────────┘
                                │
              ┌─────────────────┼─────────────────┐
              │                 │                 │
              ▼                 ▼                 ▼
       Potentiometer           I2C           GPIO Outputs
              │                 │                 │
              ▼            ┌────┴────┐       ┌────┼────┐
             A0            ▼         ▼      ▼    ▼    ▼
                         LCD       OLED   Green Red Buzzer
                        0x27       0x3C    LED  LED
```

### 📋 Evidence Included

| Evidence                  | Purpose                          |
| ------------------------- | -------------------------------- |
| 🔌 Circuit screenshot     | Circuit implementation proof     |
| 🟢 Normal screenshot      | Normal-state verification        |
| 🔴 Low-alert screenshot   | Low-threshold verification       |
| 🚨 High-alert screenshot  | High-threshold verification      |
| 🧪 Wokwi project          | Interactive simulation           |
| 📊 Sample BPM data        | Reproducible test data           |
| 🖥️ Serial output         | Firmware diagnostics             |
| 📐 Wiring documentation   | Pin-level hardware documentation |
| ⚙️ Firmware specification | Architecture documentation       |

---

# 📁 Repository Structure

```text
heartbeat-monitor-alert-system/
│
├── arduino_code/
│   └── heartbeat_monitor_real.ino
│
├── circuit_diagram/
│   ├── circuit.png
│   └── wiring.md
│
├── data/
│   └── sample_bpm.csv
│
├── docs/
│   ├── architecture.md
│   ├── development_log.md
│   ├── firmware_design.md
│   └── interview_questions.md
│
├── outputs/
│   └── serial_output.txt
│
├── reports/
│   └── testing.md
│
├── screenshots/
│   ├── normal_state.png
│   ├── low_alert.png
│   └── high_alert.png
│
├── simulation/
│   └── heartbeat_monitor_wokwi.ino
│
├── src/
│   ├── README.md
│   ├── main/
│   │   └── main.ino
│   ├── bpm/
│   │   ├── bpm.cpp
│   │   └── bpm.h
│   ├── input/
│   │   ├── input.cpp
│   │   └── input.h
│   ├── alerts/
│   │   ├── alerts.cpp
│   │   └── alerts.h
│   ├── display/
│   │   ├── display.cpp
│   │   └── display.h
│   ├── diagnostics/
│   │   ├── diagnostics.cpp
│   │   └── diagnostics.h
│   └── system/
│       ├── state_machine.cpp
│       └── state_machine.h
│
├── diagram.json
├── .gitignore
├── LICENSE
└── README.md
```

---

# 🚀 Installation & Setup

## Prerequisites

Install:

* Arduino IDE
* Git
* GitHub account
* Wokwi

## Required Arduino Libraries

```text
LiquidCrystal_I2C
Adafruit GFX Library
Adafruit SSD1306
```

`Wire` is included with the Arduino environment.

---

# 📥 Clone Repository

```bash
git clone https://github.com/sujalkrshaw/heartbeat-monitor-alert-system.git
cd heartbeat-monitor-alert-system
```

> Replace `sujalkrshaw` with your GitHub username if required.

---

# ⚙️ Arduino Configuration

Select:

```text
Board:
Arduino UNO
```

Serial Monitor:

```text
115200 baud
```

### Real Hardware Firmware

```text
arduino_code/heartbeat_monitor_real.ino
```

### Wokwi Firmware

```text
simulation/heartbeat_monitor_wokwi.ino
```

---

# ▶️ Wokwi Setup

Open the project in Wokwi and verify:

```text
diagram.json
```

Start the simulation and adjust the potentiometer to change the simulated BPM.

Observe:

* BPM changes
* State transitions
* LCD output
* OLED output
* LED behavior
* Buzzer behavior
* Serial diagnostics

---

# 🛠️ Configuration

| Parameter        | Purpose               | Default |
| ---------------- | --------------------- | ------- |
| `MIN_BPM`        | Minimum simulated BPM | 40      |
| `MAX_BPM`        | Maximum simulated BPM | 140     |
| `LOW_THRESHOLD`  | Low-alert boundary    | 50      |
| `HIGH_THRESHOLD` | High-alert boundary   | 100     |
| `LCD_ADDRESS`    | LCD I2C address       | 0x27    |
| `OLED_ADDRESS`   | OLED I2C address      | 0x3C    |
| `BUZZER_PIN`     | Buzzer GPIO           | D8      |
| `GREEN_LED_PIN`  | Green LED GPIO        | D9      |
| `RED_LED_PIN`    | Red LED GPIO          | D10     |
| `POT_PIN`        | Analog input          | A0      |

---

# 🔐 Security Considerations

This is currently a standalone embedded prototype with no network communication or credential storage.

Therefore, mechanisms such as:

* Authentication
* Authorization
* TLS
* API keys
* MQTT credentials
* Cloud access control

are not currently applicable.

### Current Security Limitations

The prototype does not implement:

* Secure boot
* Firmware signing
* Encrypted storage
* Network authentication
* Secure wireless communication

These would become relevant in a future connected version.

---

# 📈 Future Improvements

## 🔌 Hardware

* Replace potentiometer with a real pulse sensor
* Add analog signal-conditioning circuitry
* Add dedicated sensor interface
* Improve power management

## ⚙️ Firmware

* Digital filtering
* Peak detection
* Refractory-period handling
* Signal-quality detection
* Sensor fault detection
* Watchdog timer
* Automated unit testing
* Hardware-in-the-loop testing

## 📊 Data

* Historical BPM logging
* EEPROM/SD-card storage
* Timestamped event logging
* Statistical analysis

## 🌐 Connectivity

Potential future migration to an **ESP32** with:

```text
Wi-Fi
Bluetooth
MQTT
Web Dashboard
```

---

# 🧭 Development Roadmap

```text
                    CURRENT PROTOTYPE
                           │
                           ▼
                  Potentiometer Input
                           │
                           ▼
                      Arduino UNO
                           │
                           ▼
                     BPM Engine
                           │
                           ▼
                     State Machine
                           │
             ┌─────────────┼─────────────┐
             ▼             ▼             ▼
            LCD           OLED        Alerts
             │             │             │
             └─────────────┼─────────────┘
                           ▼
                    Wokwi Validation
                           │
                           ▼
                     NEXT VERSION
                           │
                           ▼
                    Real Pulse Sensor
                           │
                           ▼
                  Signal Conditioning
                           │
                           ▼
                 Filtering + Detection
                           │
                           ▼
                    Reliable BPM
                           │
                           ▼
                         ESP32
                           │
                    ┌──────┴──────┐
                    ▼             ▼
                  Wi-Fi          MQTT
                    │             │
                    └──────┬──────┘
                           ▼
                     Web Dashboard
```

---

# 🏆 What This Project Demonstrates

This project is designed to demonstrate more than basic Arduino component interfacing.

### 🔌 Embedded Engineering

* ADC acquisition
* GPIO control
* I2C communication
* UART diagnostics
* Timing management
* Peripheral integration

### ⚙️ Firmware Engineering

* Modular C/C++ design
* State-machine implementation
* Non-blocking scheduling
* Input processing
* Output management
* Error handling
* Debugging

### 🧪 Engineering Validation

* Boundary testing
* State-transition testing
* I2C verification
* Simulation-based testing
* Reproducible test data
* Serial diagnostics

### 💻 Software Engineering

* Git version control
* Structured repository organization
* Separation of concerns
* Maintainable architecture
* Technical documentation

---

# ⚠️ Current Limitations

The current prototype has the following limitations:

* 🫀 The potentiometer simulates BPM rather than measuring a real heartbeat.
* No physiological pulse waveform is acquired.
* No ECG signal processing is implemented.
* No medical-grade sensor validation is implemented.
* No wireless communication is currently implemented.
* No cloud backend is currently implemented.
* No encrypted data storage is implemented.
* Alert thresholds are educational software thresholds.
* Wokwi simulation does not reproduce real physiological sensor behavior.

---

# 🩺 Safety Disclaimer

> ⚠️ **This project is an educational embedded-systems prototype and is NOT a medical device.**

It must not be used for:

* Medical diagnosis
* Patient monitoring
* Emergency decisions
* Clinical measurements
* Treatment decisions

A real medical monitoring product would require appropriate hardware validation, software validation, safety engineering, clinical evaluation, testing, and regulatory approval.

---

# 👨‍💻 Author

## SUJAL KUMAR SHAW

**B.Tech — Electronics & Communication Engineering**

### Interests

`Embedded Systems` • `Firmware` • `IoT` • `Electronics` • `C/C++` • `Hardware/Software Integration`

---

# ⭐ Support the Project

If this project helped you understand:

* Embedded firmware architecture
* ADC processing
* I2C communication
* State-machine design
* Non-blocking timing
* Hardware/software integration
* Wokwi simulation

consider giving the repository a ⭐.

### 🚀 Built to Learn. Engineered to Demonstrate.
