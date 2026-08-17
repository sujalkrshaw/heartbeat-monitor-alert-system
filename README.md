# 🚀 Heartbeat Monitor & Alert Embedded System

> 🫀 A modular Arduino UNO embedded-system prototype that simulates heartbeat monitoring, converts analog input into BPM, classifies system states, and provides real-time visual, audible, display, and serial alerts.

![Platform](https://img.shields.io/badge/Platform-Arduino%20UNO-blue)
![Language](https://img.shields.io/badge/Language-C%2FC%2B%2B-orange)
![Framework](https://img.shields.io/badge/Framework-Arduino-green)
![Simulation](https://img.shields.io/badge/Simulation-Wokwi-brightgreen)
![Interface](https://img.shields.io/badge/Interface-I2C-purple)
![Status](https://img.shields.io/badge/Status-Educational%20Prototype-yellow)
![License](https://img.shields.io/badge/License-MIT-yellow)

---

# 📌 Project Overview

The **Heartbeat Monitor & Alert Embedded System** is a modular embedded-systems prototype designed to demonstrate real-time analog input processing, BPM calculation, state-machine control, peripheral interfacing, and alert generation using an **Arduino UNO**.

🫀 Instead of using a physical pulse sensor, the prototype uses a potentiometer connected to the Arduino ADC to generate a controllable simulated BPM value between approximately:

```text
40 - 140 BPM
```

The firmware processes the simulated BPM and classifies the system into:

```text
LOW ALERT
NORMAL
HIGH ALERT
```

The current state is simultaneously communicated through:

* 🖥️ 16x2 I2C LCD
* 📟 SSD1306 I2C OLED
* 🟢 Green LED
* 🔴 Red LED
* 🔔 Buzzer
* 🖥️ Serial diagnostics

### 🔧 Engineering Focus

Unlike a basic Arduino demonstration, this project focuses on:

* 🧩 Modular C/C++ firmware architecture
* 🔄 State-machine based decision logic
* ⏱️ Non-blocking timing using `millis()`
* 📡 I2C peripheral integration
* 📊 ADC-based input processing
* 🧪 Boundary-condition testing
* 🐛 Serial diagnostics and debugging
* 🖥️ Wokwi simulation
* 📁 Reproducible test data
* 🔌 Hardware/software separation for future sensor integration

### 🧠 Skills Demonstrated

**Embedded Systems • Firmware Development • C/C++ • Arduino • Electronics • I2C • ADC • GPIO • State Machines • Debugging • Testing • Git/GitHub**

---

# 🎯 Problem Statement

## ❗ Problem

Embedded monitoring systems must continuously acquire input data, process that data, determine the current operating condition, and provide an appropriate response without blocking the system.

A heartbeat-monitoring concept is a useful example because it combines:

* Sensor acquisition
* Timing
* Signal interpretation
* State classification
* Display handling
* Alert generation

## 💡 Why It Matters

This type of architecture is applicable to many embedded systems where a controller must react to changing sensor data in real time.

The engineering challenge is not only reading a sensor, but also creating a reliable software flow:

```text
Input → Processing → Decision → Output → Monitoring
```

## ⚠️ Existing Limitation

A basic microcontroller project often places all logic inside a single large `loop()` function.

This can make the firmware:

* Difficult to maintain
* Difficult to test
* Difficult to debug
* Difficult to extend
* Tightly coupled to hardware

## ✅ Proposed Solution

This project separates the firmware into functional modules for:

```text
Input
   ↓
BPM Processing
   ↓
State Machine
   ↓
Alerts / Displays / Diagnostics
```

The modular design makes it easier to replace the simulated potentiometer input with a real pulse sensor in a future version.

---

# 💡 Objectives

The primary objectives are:

1. 📥 Read an analog input using the Arduino UNO ADC.
2. 📊 Convert the ADC value into a simulated BPM range.
3. ❤️ Generate and measure simulated heartbeat intervals.
4. 🧠 Classify BPM into LOW, NORMAL, and HIGH states.
5. 🚨 Control LEDs and a buzzer according to system state.
6. 🖥️ Display system information on LCD and OLED peripherals.
7. ⏱️ Implement non-blocking timing using `millis()`.
8. 🐛 Provide serial diagnostics for debugging and verification.
9. 🧪 Validate the design using Wokwi simulation.
10. 🧩 Maintain a modular firmware architecture suitable for future expansion.

---

# 👥 Target Users / Use Cases

This project is primarily intended for:

* 🎓 Embedded-systems students
* 💻 Firmware-development learners
* 🔌 Electronics engineers
* 🛠️ Arduino developers
* 👨‍💼 Embedded-software recruiters reviewing portfolio projects
* 🧑‍💻 Developers learning hardware/software integration
* 🧪 Educational embedded-system laboratories

Potential engineering use cases include:

* Sensor processing
* State-machine control
* Embedded alert systems
* Real-time monitoring concepts
* Human-machine interfaces

---

# 🏗️ System Architecture

```text
                 [POTENTIOMETER]
                  Simulated BPM
                       Input
                         │
                         │ Analog
                         ▼
                 [ARDUINO UNO ADC]
                         │
                         ▼
                   [INPUT MODULE]
                         │
                         ▼
                    [BPM ENGINE]
                         │
                         ▼
                   [STATE MACHINE]
                         │
              ┌──────────┼──────────┐
              │          │          │
              ▼          ▼          ▼
         [DISPLAY]    [ALERTS] [DIAGNOSTICS]
              │          │          │
          ┌───┴───┐   ┌──┼───┐      │
          ▼       ▼   ▼  ▼   ▼      ▼
         LCD     OLED Green Red   Serial
                       LED  LED
                            │
                          Buzzer
```

## Major Components

| Component      | Purpose                                        |
| -------------- | ---------------------------------------------- |
| Arduino UNO    | Main microcontroller                           |
| Potentiometer  | Simulated analog heartbeat input               |
| BPM Engine     | Converts input and calculates heartbeat timing |
| State Machine  | Determines system operating state              |
| 16x2 I2C LCD   | Compact status display                         |
| SSD1306 OLED   | Detailed status display                        |
| Green LED      | Indicates NORMAL state                         |
| Red LED        | Indicates ALERT state                          |
| Buzzer         | Provides audible alert                         |
| Serial Monitor | Firmware diagnostics                           |

---

# 🔄 System Workflow

```text
Power ON
   ↓
Initialize Hardware
   ↓
Read Potentiometer
   ↓
ADC Sampling
   ↓
ADC → BPM Conversion
   ↓
Calculate Beat Interval
   ↓
Generate Simulated Beat
   ↓
Calculate Measured BPM
   ↓
Classify System State
   ↓
Update Outputs
   ├── Green LED
   ├── Red LED
   └── Buzzer
   ↓
Update Displays
   ├── LCD
   └── OLED
   ↓
Serial Diagnostics
   ↓
Repeat
```

### Processing Sequence

1. Arduino initializes GPIO, Serial, I2C, LCD, OLED, and firmware modules.
2. Potentiometer voltage is sampled through ADC channel A0.
3. The 10-bit ADC value is converted into a simulated BPM.
4. BPM is constrained to approximately 40–140 BPM.
5. A heartbeat interval is calculated from the BPM.
6. Simulated heartbeat events are generated using non-blocking timing.
7. Measured BPM is calculated from the simulated interval.
8. The state machine classifies the BPM.
9. LEDs and buzzer are updated according to the current state.
10. LCD and OLED displays are updated.
11. Serial diagnostics report system information.
12. The process repeats continuously.

---

# 🔧 Hardware

| Component     | Specification            | Purpose             |
| ------------- | ------------------------ | ------------------- |
| Arduino UNO   | ATmega328P, 10-bit ADC   | Main controller     |
| Potentiometer | Analog variable resistor | Simulated BPM input |
| LCD           | 16x2 I2C, `0x27`         | Status display      |
| OLED          | SSD1306 I2C, `0x3C`      | Detailed display    |
| Green LED     | 5 mm + 220 Ω resistor    | NORMAL indicator    |
| Red LED       | 5 mm + 220 Ω resistor    | ALERT indicator     |
| Buzzer        | 5 V simulation buzzer    | Audible alert       |

---

# 🔌 Pin Configuration

| Device        | Pin      | Arduino GPIO      | Function         |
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
| LED/Buzzer    | GND      | GND               | Common ground    |

> ⚡ **Electrical note:** Each LED is connected through a current-limiting resistor. GPIO current limits and power requirements should be verified before physical deployment.

---

# 📐 I2C Architecture

The LCD and OLED share the Arduino UNO I2C bus.

```text
                    Arduino UNO
                        │
             ┌──────────┴──────────┐
             │                     │
        A4 / SDA               A5 / SCL
             │                     │
       ┌─────┴─────┐         ┌─────┴─────┐
       │           │         │           │
       ▼           ▼         ▼           ▼
   LCD 0x27    OLED 0x3C   LCD 0x27   OLED 0x3C
```

An I2C scanner was used during development to verify both devices.

Expected result:

```text
I2C device found at 0x27
I2C device found at 0x3C

Devices found: 2
```

---

# 💻 Software Stack

## Firmware

* C
* C++
* Arduino Framework
* Arduino UNO
* Modular firmware architecture
* `millis()` based non-blocking timing

## Libraries

* `Wire`
* `LiquidCrystal_I2C`
* `Adafruit GFX Library`
* `Adafruit SSD1306`

## Communication

* I2C
* UART / Serial

> 📡 No wireless communication is currently implemented.

## Cloud / Backend

**Not applicable.**

This is a standalone embedded prototype.

## Visualization

* 16x2 I2C LCD
* SSD1306 OLED
* Arduino Serial Monitor

## Development Tools

* Arduino IDE
* Wokwi
* Git
* GitHub

---

# 🧠 Core Engineering Concepts

This project demonstrates:

* 🔌 Embedded Systems
* ⚙️ Firmware Development
* 💻 C/C++ Programming
* 🎛️ ADC Acquisition
* 🔧 GPIO Management
* 📡 I2C Communication
* 🖥️ UART/Serial Communication
* LCD Interfacing
* OLED Interfacing
* 💡 LED Control
* 🔔 Buzzer Control
* 🧠 State Machine Design
* 🔄 Event-Driven Processing
* ⏱️ Non-Blocking Timing
* 🧩 Modular Firmware Architecture
* 🔗 Hardware/Software Integration
* 🐛 Debugging
* 🧪 Simulation
* 📊 Test-Case Design
* 📏 Boundary Testing
* 📝 Technical Documentation
* 🌐 Git/GitHub Version Control

---

# ⚙️ Key Features

## Core Features

* 🎛️ Potentiometer-based simulated BPM input
* 📊 ADC-to-BPM conversion
* ❤️ Simulated heartbeat timing
* 📈 BPM calculation
* 🚦 LOW/NORMAL/HIGH state classification
* 🖥️ LCD status display
* 📟 OLED status display
* 🟢 LED status indication
* 🔴 Alert indication
* 🔔 Audible buzzer alerts
* 🖥️ Serial diagnostics

## Advanced Features

* 🧩 Modular C/C++ firmware structure
* 🧠 State-machine based control
* ⏱️ Non-blocking timing using `millis()`
* 📦 Separate input, BPM, display, alert, and diagnostic modules
* 📡 I2C device verification
* 🧪 Reproducible Wokwi simulation

## Reliability Features

* Input range constraints
* Explicit state handling
* Threshold boundary testing
* Display initialization checking
* Diagnostic logging
* Hardware/application separation

---

# 🔐 Security Considerations

This prototype does not communicate over a network and does not store user credentials or sensitive information.

Therefore, traditional IoT security mechanisms such as:

* Authentication
* Authorization
* TLS
* API keys
* MQTT credentials
* Cloud access control

are not applicable to the current standalone implementation.

## Security Limitations

The current prototype does not implement:

* Secure boot
* Firmware signing
* Encrypted storage
* Network authentication
* Secure wireless communication

These would become relevant if the system were extended with Wi-Fi/Bluetooth or cloud connectivity.

---

# 🧩 Design Decisions & Trade-offs

## Decision 1 — Potentiometer Instead of Pulse Sensor

**Chosen:** Potentiometer

**Reason:**
The potentiometer provides a deterministic and easily controllable analog input for testing different BPM conditions.

**Alternative:**
Real pulse sensor.

**Trade-off:**
The potentiometer makes software validation easier, but it does not represent an actual physiological heartbeat signal.

---

## Decision 2 — Arduino UNO

**Chosen:** Arduino UNO / ATmega328P

**Reason:**

* Accessible ADC
* Sufficient GPIO
* I2C support
* Simple development environment
* Strong educational ecosystem

**Alternative:**

* ESP32
* STM32
* RP2040

**Trade-off:**
The UNO has limited RAM, flash, processing power, and connectivity compared with modern MCUs.

---

## Decision 3 — I2C Displays

**Chosen:** I2C LCD + I2C OLED

**Reason:**
Both displays can share the same two-wire I2C bus using different addresses.

```text
LCD  = 0x27
OLED = 0x3C
```

**Trade-off:**
I2C reduces GPIO usage but introduces bus, device-address, and communication dependencies.

---

## Decision 4 — `millis()` Timing

**Chosen:** Non-blocking `millis()` based timing.

**Reason:**
The system must handle multiple activities concurrently.

**Alternative:**
Long `delay()` calls.

**Trade-off:**
`millis()` based scheduling requires more careful state and timestamp management but produces a more responsive firmware architecture.

---

# 🧪 Testing & Validation

Testing was performed primarily using the **Wokwi simulation environment**.

Testing verified:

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

| Test                | Expected Result | Actual Result          | Status |
| ------------------- | --------------- | ---------------------- | ------ |
| ADC = 0             | Set BPM ≈ 40    | BPM ≈ 40               | ✅      |
| ADC = 1023          | Set BPM ≈ 140   | BPM ≈ 140              | ✅      |
| BPM = 49            | LOW ALERT       | LOW ALERT              | ✅      |
| BPM = 50            | NORMAL          | NORMAL                 | ✅      |
| BPM = 100           | NORMAL          | NORMAL                 | ✅      |
| BPM = 101           | HIGH ALERT      | HIGH ALERT             | ✅      |
| BPM = 75            | Green LED ON    | Green LED ON           | ✅      |
| BPM > 100           | Red LED ON      | Red LED ON             | ✅      |
| I2C scan            | 0x27, 0x3C      | 0x27, 0x3C             | ✅      |
| OLED initialization | OLED detected   | Verified in simulation | ✅      |

---

# 📊 Performance / Results

The following values are based on the Wokwi simulation and firmware behavior.

| Metric              | Result      | Measurement Method     |
| ------------------- | ----------- | ---------------------- |
| ADC resolution      | 10-bit      | Arduino UNO ADC        |
| ADC range           | 0–1023      | `analogRead(A0)`       |
| Simulated BPM range | ~40–140 BPM | ADC mapping            |
| LCD I2C address     | 0x27        | I2C scanner            |
| OLED I2C address    | 0x3C        | I2C scanner            |
| 40 BPM interval     | 1500 ms     | 60000 / BPM            |
| 60 BPM interval     | 1000 ms     | 60000 / BPM            |
| 100 BPM interval    | 600 ms      | 60000 / BPM            |
| 140 BPM interval    | ~428 ms     | 60000 / BPM            |
| Serial baud rate    | 115200      | Firmware configuration |

> 📊 These measurements describe the simulated educational system and are not measurements of human physiological performance.

---

# 🐛 Engineering Challenges & Solutions

## Challenge 1 — Multiple I2C Devices

### Problem

Both the LCD and OLED needed to communicate with the Arduino using the same I2C pins.

### Investigation

An I2C scanner was used to identify the connected devices.

### Root Cause

The devices were initially treated as if they required separate communication pins.

### Solution

Both devices were placed on the same I2C bus using their unique addresses:

```text
LCD  -> 0x27
OLED -> 0x3C
```

### Result

Both displays can operate simultaneously using:

```text
A4 -> SDA
A5 -> SCL
```

---

## Challenge 2 — Non-Blocking Heartbeat Timing

### Problem

Using long `delay()` calls would prevent the system from updating displays, inputs, and alerts responsively.

### Root Cause

Blocking delays stop the main application loop.

### Solution

Heartbeat timing was implemented using `millis()` and elapsed-time comparisons.

### Result

The firmware can process multiple tasks without long blocking delays.

---

## Challenge 3 — BPM State Transitions

### Problem

The system needed to reliably distinguish LOW, NORMAL, and HIGH conditions.

### Root Cause

Boundary values can easily create off-by-one classification errors.

### Solution

Explicit boundary tests were performed:

```text
49 BPM  -> LOW ALERT
50 BPM  -> NORMAL
100 BPM -> NORMAL
101 BPM -> HIGH ALERT
```

### Result

The state transitions are deterministic and testable.

---

# 🧯 Failure Handling

The current firmware provides handling for several classes of failure or abnormal conditions.

## Invalid Input

The ADC-to-BPM conversion is constrained to the configured BPM range.

## Display Initialization

Display initialization is checked during startup.

Example diagnostic:

```text
OLED OK
```

or:

```text
ERROR: OLED initialization failed!
```

## I2C Verification

An I2C scanner can verify expected devices:

```text
0x27 -> LCD
0x3C -> OLED
```

## Future Sensor Failure

The firmware architecture reserves a `SENSOR_ERROR` state for future integration with a real pulse sensor.

> ⚠️ The current potentiometer simulation cannot detect physiological sensor-contact or pulse-signal failures because it is not a real pulse sensor.

---

# 📷 Hardware / Prototype

## Circuit

Add the Wokwi/circuit screenshot here:

```text
screenshots/circuit.png
```

```markdown
![Circuit](screenshots/circuit.png)
```

## Normal State

![Normal State](screenshots/normal_state.png)

## Low Alert

![Low Alert](screenshots/low_alert.png)

## High Alert

![High Alert](screenshots/high_alert.png)

---

# 🎥 Demonstration

**Demo Video:**
Add your Wokwi screen recording or video link here.

The demonstration should cover:

1. System startup
2. I2C device detection
3. Normal BPM operation
4. Low BPM alert
5. High BPM alert
6. LCD/OLED updates
7. LED behavior
8. Buzzer behavior
9. Serial diagnostics

---

# 🧪 Simulation

## Simulation Platform

**Wokwi**

The simulation reproduces the embedded hardware environment using:

* Arduino UNO
* Potentiometer
* 16x2 I2C LCD
* SSD1306 OLED
* Green LED
* Red LED
* Buzzer

Simulation files are available in:

```text
simulation/
```

The main circuit definition is:

```text
diagram.json
```

---

# 🚀 Installation & Setup

## Prerequisites

Install:

* Arduino IDE
* Git
* GitHub account
* Wokwi

## Arduino Libraries

Install:

```text
LiquidCrystal_I2C
Adafruit GFX Library
Adafruit SSD1306
```

`Wire` is included with the Arduino environment.

---

# 📥 Clone Repository

```bash
git clone https://github.com/YOUR_USERNAME/heartbeat-monitor-alert-system.git
cd heartbeat-monitor-alert-system
```

Replace `YOUR_USERNAME` with your GitHub username.

---

# ⚙️ Arduino Configuration

Select:

```text
Board:
Arduino UNO
```

Set the Serial Monitor to:

```text
115200 baud
```

Real hardware firmware:

```text
arduino_code/heartbeat_monitor_real.ino
```

Wokwi firmware:

```text
simulation/heartbeat_monitor_wokwi.ino
```

---

# ▶️ Wokwi Setup

Open the project in Wokwi and verify:

```text
diagram.json
```

Then start the simulation.

Adjust the potentiometer to change the simulated BPM.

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
| `LOW_THRESHOLD`  | Low alert boundary    | 50      |
| `HIGH_THRESHOLD` | High alert boundary   | 100     |
| `LCD_ADDRESS`    | LCD I2C address       | 0x27    |
| `OLED_ADDRESS`   | OLED I2C address      | 0x3C    |
| `BUZZER_PIN`     | Buzzer GPIO           | D8      |
| `GREEN_LED_PIN`  | Green LED GPIO        | D9      |
| `RED_LED_PIN`    | Red LED GPIO          | D10     |
| `POT_PIN`        | Analog input          | A0      |

---

# 📁 Repository Structure

```text
heartbeat-monitor-alert-system/
│
├── src/
│   ├── README.md
│   │
│   ├── main/
│   │   └── main.ino
│   │
│   ├── bpm/
│   │   ├── bpm.cpp
│   │   └── bpm.h
│   │
│   ├── input/
│   │   ├── input.cpp
│   │   └── input.h
│   │
│   ├── alerts/
│   │   ├── alerts.cpp
│   │   └── alerts.h
│   │
│   ├── display/
│   │   ├── display.cpp
│   │   └── display.h
│   │
│   ├── diagnostics/
│   │   ├── diagnostics.cpp
│   │   └── diagnostics.h
│   │
│   └── system/
│       ├── state_machine.cpp
│       └── state_machine.h
│
├── arduino_code/
│   └── heartbeat_monitor_real.ino
│
├── simulation/
│   └── heartbeat_monitor_wokwi.ino
│
├── circuit_diagram/
│   └── wiring.md
│
├── data/
│   └── sample_bpm.csv
│
├── outputs/
│   └── serial_output.txt
│
├── screenshots/
│   ├── circuit.png
│   ├── normal_state.png
│   ├── low_alert.png
│   └── high_alert.png
│
├── reports/
│   └── testing.md
│
├── docs/
│   ├── development_log.md
│   ├── architecture.md
│   ├── firmware_design.md
│   └── interview_questions.md
│
├── diagram.json
├── README.md
├── .gitignore
└── LICENSE
```

---

# 📈 Future Improvements

## 🔌 Hardware

* Replace potentiometer with a real pulse sensor
* Add signal-conditioning circuitry
* Improve power management
* Add dedicated sensor interface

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

Potential future migration to:

```text
ESP32
```

with potential:

```text
Wi-Fi
Bluetooth
MQTT
Web Dashboard
```

---

# ⚠️ Current Limitations

This project currently has the following limitations:

* 🫀 The potentiometer simulates BPM instead of measuring a real heartbeat.
* No physiological pulse waveform is acquired.
* No ECG signal processing is implemented.
* No medical-grade sensor validation is implemented.
* No wireless communication is currently implemented.
* No cloud backend is currently implemented.
* No encrypted data storage is implemented.
* Alert thresholds are educational software thresholds.
* Wokwi simulation does not represent real physiological sensor behavior.

---

# 🧭 Engineering Roadmap

```text
                    CURRENT
                       │
                       ▼
             Potentiometer Input
                       │
                       ▼
                Arduino UNO
                       │
              ┌────────┴────────┐
              ▼                 ▼
          BPM Engine       State Machine
              │                 │
              └────────┬────────┘
                       ▼
             LCD / OLED / Alerts
                       │
                       ▼
                 Wokwi Testing
                       │
                       ▼
                    NEXT
                       │
                       ▼
                Real Pulse Sensor
                       │
                       ▼
             Signal Conditioning
                       │
                       ▼
             Filtering + Peak Detection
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

### Embedded Engineering

* ADC acquisition
* GPIO control
* I2C communication
* UART diagnostics
* Timing management
* Peripheral integration

### Firmware Engineering

* Modular C/C++ design
* State-machine implementation
* Non-blocking scheduling
* Input processing
* Error handling
* Debugging

### Engineering Validation

* Boundary testing
* Simulation-based testing
* I2C verification
* Reproducible test data
* State-transition validation

### Software Engineering

* Git version control
* Structured repository organization
* Technical documentation
* Separation of concerns
* Maintainable architecture

---

# ⚠️ Safety Disclaimer

> 🩺 **This project is an educational embedded-systems prototype and is NOT a medical device.**

It must not be used for:

* Medical diagnosis
* Patient monitoring
* Emergency decisions
* Clinical measurements
* Treatment decisions

A real medical monitoring product would require appropriate hardware validation, software validation, safety engineering, clinical evaluation, testing, and regulatory approval.

---

# 👨‍💻 Author

**SUJAL KUMAR SHAW**

B.Tech — Electronics & Communication Engineering

Interested in:

**Embedded Systems • Firmware • IoT • Electronics • C/C++ • Hardware/Software Integration**

---

# ⭐ If You Find This Project Useful

If this project helped you understand embedded firmware architecture, ADC processing, I2C communication, state machines, or Wokwi simulation, consider giving the repository a ⭐.

**Built to learn. Engineered to demonstrate. 🚀**
