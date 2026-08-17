# ❤️ Heartbeat Monitor with Alert System

> **Arduino-based Embedded Systems prototype for heartbeat/BPM monitoring, display, and threshold-based alerts.**

## ⚠️ Educational & Medical Disclaimer

This project is an **educational embedded-systems prototype**, not a medical diagnostic device. Hobby-grade pulse sensors can produce approximate readings and are sensitive to placement, motion, ambient noise, and signal quality. Do **not** use this project or its thresholds for medical decisions.

---

## 1. Project Overview

The system acquires a pulse signal, detects heartbeat events, calculates beats per minute (BPM), compares the result against configurable demonstration thresholds, and drives a display plus LED/buzzer status indicators.

### Signal workflow

```text
Pulse Sensor / Simulated Beat Source
              ↓
       Signal Acquisition
              ↓
     Filtering / Baseline
              ↓
       Peak Detection
              ↓
     Beat-to-Beat Interval
              ↓
       BPM = 60000 / Δt
              ↓
       Moving Average
              ↓
       Threshold Logic
       ↙       ↓       ↘
     LOW    NORMAL     HIGH
      ↓        ↓         ↓
   Red +    Green +    Red +
   Buzzer   Buzzer OFF  Buzzer
```

## 2. Engineering Objectives

- Real-time sensor acquisition
- Analog signal processing basics
- Heartbeat peak detection
- Inter-beat interval measurement
- BPM calculation
- Moving-average smoothing
- Threshold-based embedded decision logic
- LCD interfacing
- GPIO control for LEDs and buzzer
- Serial debugging
- Hardware/simulation separation
- Reproducible testing and GitHub documentation

## 3. Recommended Student Build

**Primary hardware:** Arduino UNO + hobby pulse sensor + 16x2 LCD + buzzer + green/red LEDs.

**Virtual build:** Wokwi + Arduino UNO + potentiometer as a controllable simulated BPM source.

Wokwi supports Arduino UNO, analog inputs, LCD1602, potentiometers, LEDs, resistors, and buzzers. Its analog simulation is intentionally limited, so this repository uses a software-generated heartbeat source for the virtual BPM demonstration rather than pretending that a potentiometer is a physical pulse waveform. 

## 4. Hardware Options

| Option | Hardware | Difficulty | Output | Hardware required? |
|---|---|---:|---|---|
| Easy | UNO + Pulse Sensor + Serial + LED/Buzzer | Beginner | Serial BPM + alert | Yes |
| Recommended | UNO + Pulse Sensor + LCD + LEDs + Buzzer | Beginner/Intermediate | BPM + status + alerts | Yes |
| Advanced | ESP32 + MAX30102 + OLED + Wi-Fi/BLE + logging | Intermediate/Advanced | Local + connected monitoring | Yes |

## 5. Components

| Component | Purpose |
|---|---|
| Arduino UNO | Sensor acquisition and control logic |
| Pulse Sensor | Hobby-grade pulse waveform input |
| 16x2 LCD | BPM/status display |
| Green LED | Normal status |
| Red LED | Alert status |
| Buzzer | Audible alert |
| 220 Ω resistors | LED current limiting |
| Breadboard | Prototyping |
| Jumper wires | Connections |
| USB/power supply | System power |

## 6. Pin Mapping — Recommended Hardware

### Pulse sensor

| Pulse Sensor | Arduino UNO |
|---|---|
| VCC | 5V or sensor-rated supply |
| GND | GND |
| SIGNAL | A0 |

> Follow the voltage requirements of the exact pulse sensor module you own.

### LCD 16x2 — 4-bit mode

| LCD | Arduino |
|---|---|
| VSS | GND |
| VDD | 5V |
| RW | GND |
| RS | D12 |
| E | D11 |
| D4 | D10 |
| D5 | D9 |
| D6 | D5 |
| D7 | D4 |
| A | 5V |
| K | GND |

For a physical LCD, use the module's recommended contrast connection/potentiometer if required.

### LEDs and buzzer

| Device | Arduino |
|---|---|
| Green LED anode | D6 through 220 Ω |
| Green LED cathode | GND |
| Red LED anode | D7 through 220 Ω |
| Red LED cathode | GND |
| Buzzer + | D8 |
| Buzzer − | GND |

## 7. Architecture

### Inputs

- Pulse sensor analog signal
- Optional future reset/control input
- Optional future configurable thresholds

### Processing

1. Sample analog signal.
2. Apply a simple low-pass filter.
3. Track a slowly changing baseline.
4. Calculate the AC component.
5. Detect rising threshold crossings.
6. Reject beats inside a refractory interval.
7. Calculate beat-to-beat interval.
8. Convert interval to BPM.
9. Average recent intervals.
10. Compare BPM against demonstration thresholds.

### Outputs

- BPM
- Status: WAIT / NORMAL / LOW / HIGH
- LCD
- Green LED
- Red LED
- Buzzer
- Serial Monitor

## 8. BPM Calculation

```text
BPM = 60,000 / beat_interval_ms
```

Examples:

```text
1000 ms → 60 BPM
750 ms  → 80 BPM
600 ms  → 100 BPM
```

A moving average over several beat intervals reduces jitter caused by individual noisy measurements.

## 9. Alert Logic

For this educational prototype:

| BPM condition | LCD | Green | Red | Buzzer |
|---|---|---|---|---|
| Below 50 | LOW | OFF | ON | ON |
| 50–100 | NORMAL | ON | OFF | OFF |
| Above 100 | HIGH | OFF | ON | ON |
| No detected pulse | WAIT | OFF | OFF | OFF |

**These thresholds are demonstration values only.** Actual heart-rate interpretation depends on age, activity, health status, medication, measurement conditions, and other context.

## 10. Source Code

### Real hardware

`arduino_code/heartbeat_monitor_real.ino`

This version reads the analog pulse sensor, performs filtering/baseline tracking, detects threshold crossings, calculates BPM, updates the LCD, and drives alerts.

### Wokwi simulation

`simulation/heartbeat_monitor_wokwi.ino`

The Wokwi version uses a potentiometer as a **simulation control**. Turning the knob selects a target BPM range. The firmware generates beat events at that rate and exercises the BPM calculation, display, and alert logic.

This distinction is intentional: Wokwi has limited analog simulation, so the virtual setup demonstrates the embedded processing and output behavior without claiming to be a physical pulse-sensor model.

## 11. Wokwi Setup

1. Open Wokwi.
2. Create an Arduino UNO project.
3. Add the components represented in `simulation/diagram.json`.
4. Paste `simulation/heartbeat_monitor_wokwi.ino` into the sketch.
5. Run the simulation.
6. Open Serial Monitor.
7. Turn the potentiometer.
8. Observe the simulated BPM.
9. Move toward a low BPM region.
10. Move toward a high BPM region.
11. Verify LED and buzzer behavior.

### Suggested demonstrations

- Around 60–90 BPM → NORMAL
- Below 50 BPM → LOW
- Above 100 BPM → HIGH

## 12. Expected Serial Output

```text
sim_target_bpm=82.4, measured_bpm=82.5, interval_ms=728, status=NORMAL
sim_target_bpm=43.2, measured_bpm=43.3, interval_ms=1388, status=LOW
sim_target_bpm=124.7, measured_bpm=124.6, interval_ms=481, status=HIGH
```

## 13. Testing Strategy

| Test | Input condition | Expected result | Pass criteria |
|---|---|---|---|
| Startup | Power/reset | Ready message | LCD initializes |
| No pulse | No valid beat | WAIT | No alarm |
| Normal | Simulated 60–100 BPM | NORMAL | Green ON |
| Low | <50 BPM | LOW | Red + buzzer |
| High | >100 BPM | HIGH | Red + buzzer |
| Noise | Rapid false transitions | Limited false beats | Refractory logic rejects close peaks |
| Disconnect | Sensor unavailable | WAIT/no stable BPM | No misleading stable result |
| Display | Valid BPM | BPM + status | Refreshes correctly |
| Serial | Running system | Debug values | Raw/processed data visible |
| Reset | MCU reset | Clean startup | Outputs return to safe state |

## 14. Common Failure Modes

### BPM jumps randomly

Possible causes:
- Finger movement
- Poor sensor contact
- Ambient light/noise
- Threshold too low
- Sensor saturation

Mitigations:
- Keep finger steady.
- Adjust sensor placement.
- Increase detection threshold.
- Improve filtering.
- Reject implausibly short intervals.

### BPM stays at zero

Check:
- VCC/GND
- Signal-to-A0 connection
- Sensor output level
- Serial raw signal
- Finger placement
- Sensor-specific library/module requirements

### LCD is blank

Check:
- RS/E/D4–D7 mapping
- Power and ground
- Contrast
- `lcd.begin(16, 2)`

## 15. Folder Structure

```text
Heartbeat-Monitor-Alert-Embedded-System/
├── arduino_code/
│   └── heartbeat_monitor_real.ino
├── simulation/
│   ├── heartbeat_monitor_wokwi.ino
│   ├── diagram.json
│   └── wokwi.toml
├── circuit_diagram/
│   └── wiring.md
├── data/
├── outputs/
├── screenshots/
├── reports/
├── docs/
│   ├── testing.md
│   ├── interview_questions.md
│   └── development_log.md
├── src/
├── README.md
└── .gitignore
```

## 16. Development Proof Plan

| Day | Work | Commit message | Proof |
|---|---|---|---|
| 1 | Architecture/components | `docs: define system architecture` | Block diagram |
| 2 | Pulse sensor | `feat: add pulse sensor acquisition` | Raw signal |
| 3 | Detection | `feat: implement heartbeat detection` | Beat events |
| 4 | BPM | `feat: calculate and smooth bpm` | BPM serial log |
| 5 | LCD | `feat: add lcd status display` | LCD photo |
| 6 | Alerts | `feat: add threshold alert logic` | LEDs/buzzer |
| 7 | Simulation/testing | `test: add simulation scenarios` | Wokwi screenshots |
| 8 | Documentation | `docs: complete project documentation` | README preview |

## 17. Screenshot Checklist

Capture these for GitHub:

- [ ] Hardware/circuit wiring
- [ ] Full Wokwi circuit
- [ ] Raw signal/debug output
- [ ] Normal BPM
- [ ] LOW alert
- [ ] HIGH alert
- [ ] Green LED state
- [ ] Red LED state
- [ ] Buzzer state
- [ ] LCD output
- [ ] Serial Monitor
- [ ] Source code
- [ ] Repository structure
- [ ] README preview
- [ ] Test results

## 18. GitHub Commands

```bash
git init
git add .
git commit -m "feat: initialize heartbeat monitoring prototype"
git branch -M main
git remote add origin https://github.com/YOUR_USERNAME/Heartbeat-Monitor-Alert-Embedded-System.git
git push -u origin main
```

Use meaningful incremental commits instead of one giant upload.

## 19. Suggested Repository Metadata

**Repository name**

```text
Heartbeat-Monitor-Alert-Embedded-System
```

**Description**

```text
Embedded systems-based heartbeat monitoring prototype with BPM calculation, display output, and threshold-based alerts using Arduino.
```

**Topics**

```text
embedded-systems
arduino
esp32
pulse-sensor
heartbeat-monitor
biomedical
embedded-c
sensors
lcd
automation
```

## 20. Limitations

- Hobby-grade pulse sensing is approximate.
- Motion artifacts can produce false detections.
- The basic algorithm is not a clinical-grade ECG/PPG processing pipeline.
- Demonstration thresholds are not medical thresholds.
- Wokwi simulation does not reproduce the complete physical optical sensor behavior.
- No clinical validation has been performed.

## 21. Future Improvements

- MAX30102 optical sensor
- ESP32
- OLED display
- BLE/Wi-Fi connectivity
- Cloud dashboard
- Event logging
- SD-card storage
- Better digital filtering
- Adaptive peak detection
- Signal-quality index
- Watchdog/error recovery
- Battery operation
- Enclosure
- Formal validation against a reference device

## 22. Learning Outcomes

This project demonstrates practical understanding of:

- Microcontroller programming
- Embedded C/Arduino programming
- ADC-based sensor acquisition
- Sampling
- Filtering
- Peak detection
- Timing using `millis()`
- BPM computation
- Moving averages
- GPIO control
- LCD interfacing
- Serial debugging
- Alert-state design
- Hardware/software integration
- Simulation-based testing
- Engineering documentation

## 23. Interview Summary

A strong one-line explanation:

> "I built an Arduino-based embedded heartbeat-monitoring prototype that acquires a pulse signal, detects beat-to-beat intervals, calculates and smooths BPM, displays the result on a 16x2 LCD, and generates configurable educational alerts using LEDs and a buzzer."

## 24. Author

**Student Embedded Systems Project**

Replace this section with your name, college, LinkedIn, and GitHub profile before publishing.
