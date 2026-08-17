# Heartbeat Monitor & Alert Embedded System

## Circuit Wiring Documentation

**Author:** SUJAL KUMAR SHAW
**Platform:** Arduino UNO
**Simulation:** Wokwi
**Input:** Potentiometer-based simulated BPM
**Displays:** 16x2 I2C LCD + SSD1306 I2C OLED
**Alert Devices:** Red LED + Green LED + Buzzer
**Communication:** I2C

---

# 1. Project Overview

The **Heartbeat Monitor & Alert Embedded System** is an educational embedded-systems prototype developed using an **Arduino UNO**.

The system uses a **potentiometer to simulate heartbeat rate**. The potentiometer generates an analog voltage that is read by the Arduino UNO ADC through **A0**.

The ADC value is converted into a simulated BPM value in the range:

```text
40 - 140 BPM
```

The calculated BPM is classified into three operating states:

* **LOW ALERT**
* **NORMAL**
* **HIGH ALERT**

The current system state is displayed on both an **I2C 16x2 LCD** and an **SSD1306 I2C OLED**.

Visual and audible alerts are generated using:

* 🟢 **Green LED** → Normal condition
* 🔴 **Red LED** → Low/High alert condition
* 🔔 **Buzzer** → Alert notification

> **Important:** This project is intended for embedded-systems learning and portfolio demonstration. It is **NOT a medical device**.

---

# 2. Hardware Components

| Component      |    Quantity | Purpose                   |
| -------------- | ----------: | ------------------------- |
| Arduino UNO    |           1 | Main microcontroller      |
| Potentiometer  |           1 | Simulated BPM input       |
| 16x2 I2C LCD   |           1 | Text display              |
| SSD1306 OLED   |           1 | Status/diagnostic display |
| Green LED      |           1 | Normal-state indicator    |
| Red LED        |           1 | Alert-state indicator     |
| 220 Ω resistor |           2 | LED current limiting      |
| Buzzer         |           1 | Audible alert             |
| Jumper wires   | As required | Electrical connections    |

---

# 3. Arduino UNO Pin Assignment

| Arduino Pin | Function       | Connected Device           |
| ----------- | -------------- | -------------------------- |
| **A0**      | Analog input   | Potentiometer SIG          |
| **A4**      | I2C SDA        | LCD + OLED                 |
| **A5**      | I2C SCL        | LCD + OLED                 |
| **D8**      | Digital output | Buzzer                     |
| **D9**      | Digital output | Green LED                  |
| **D10**     | Digital output | Red LED                    |
| **5V**      | Power          | LCD / OLED / Potentiometer |
| **GND**     | Ground         | All devices                |

---

# 4. Complete Wiring Table

## 4.1 Potentiometer Wiring

| Potentiometer Pin | Arduino UNO |
| ----------------- | ----------- |
| **VCC**           | 5V          |
| **SIG**           | A0          |
| **GND**           | GND         |

### Connection

```text
Arduino 5V
    |
    v
+----------------+
| Potentiometer  |
+----------------+
    |
    +---- SIG ----------> A0
    |
    +---- GND ----------> Arduino GND
```

The potentiometer produces an analog voltage between approximately **0 V and 5 V**.

The Arduino UNO's 10-bit ADC converts this voltage into:

```text
0 - 1023
```

---

# 5. ADC Input

The potentiometer signal is connected to:

```text
A0
```

The firmware reads the analog value using:

```cpp
analogRead(A0);
```

ADC range:

```text
0     = Minimum input
1023  = Maximum input
```

The firmware maps this ADC value into the simulated BPM range:

```text
40 - 140 BPM
```

### Approximate Mapping

| ADC Value | Simulated BPM |
| --------: | ------------: |
|         0 |        40 BPM |
|       512 |      ≈ 90 BPM |
|      1023 |       140 BPM |

---

# 6. ADC-to-BPM Relationship

The mathematical relationship is approximately:

```text
BPM = 40 + (ADC / 1023) × 100
```

### Example 1

```text
ADC = 0

BPM = 40
```

### Example 2

```text
ADC = 1023

BPM = 140
```

The firmware constrains the final simulated BPM value to:

```text
40 <= BPM <= 140
```

---

# 7. LCD Wiring

The project uses a **16x2 LCD with an I2C interface**.

| LCD Pin | Arduino UNO |
| ------- | ----------- |
| **VCC** | 5V          |
| **GND** | GND         |
| **SDA** | A4          |
| **SCL** | A5          |

### LCD I2C Address

```text
0x27
```

---

# 8. OLED Wiring

The project uses an **SSD1306 I2C OLED display**.

| OLED Pin | Arduino UNO |
| -------- | ----------- |
| **VCC**  | 5V          |
| **GND**  | GND         |
| **SDA**  | A4          |
| **SCL**  | A5          |

### OLED I2C Address

```text
0x3C
```

---

# 9. I2C Bus Architecture

Both displays share the same I2C bus.

Arduino UNO connections:

```text
A4 -> SDA
A5 -> SCL
```

The two devices use different I2C addresses:

```text
0x27 -> 16x2 LCD
0x3C -> SSD1306 OLED
```

Therefore, both displays can operate simultaneously on the same I2C bus.

### Architecture

```text
                    Arduino UNO
                         |
                 +-------+-------+
                 |               |
                A4              A5
                SDA             SCL
                 |               |
                 +-------+-------+
                         |
                +--------+--------+
                |                 |
                v                 v
          +-----------+     +-----------+
          | LCD 0x27  |     | OLED 0x3C |
          +-----------+     +-----------+
```

---

# 10. I2C Scanner Verification

During development, the I2C bus was tested using an **I2C scanner**.

Expected result:

```text
I2C device found at 0x27
I2C device found at 0x3C
```

Total devices:

```text
Devices found: 2
```

Address assignment:

```text
0x27 -> 16x2 LCD
0x3C -> SSD1306 OLED
```

This verifies that both I2C peripherals are visible on the shared bus.

---

# 11. Green LED Wiring

The **green LED indicates the NORMAL operating state**.

### Connection

```text
Arduino D9
    |
    v
220 Ω Resistor
    |
    v
Green LED
    |
    v
GND
```

### Pin Assignment

```text
D9 -> 220 Ω -> Green LED -> GND
```

### Expected Operation

| System State | Green LED |
| ------------ | --------- |
| NORMAL       | ON        |
| LOW ALERT    | OFF       |
| HIGH ALERT   | OFF       |

---

# 12. Red LED Wiring

The **red LED indicates an alert condition**.

### Connection

```text
Arduino D10
    |
    v
220 Ω Resistor
    |
    v
Red LED
    |
    v
GND
```

### Pin Assignment

```text
D10 -> 220 Ω -> Red LED -> GND
```

### Expected Operation

| System State | Red LED |
| ------------ | ------- |
| NORMAL       | OFF     |
| LOW ALERT    | ON      |
| HIGH ALERT   | ON      |

---

# 13. LED Current-Limiting Resistors

Each LED is connected through a **220 Ω resistor**.

The resistor limits the current flowing through the LED and helps protect both:

* the LED
* the Arduino GPIO pin

General connection:

```text
GPIO -> 220 Ω Resistor -> LED -> GND
```

---

# 14. Buzzer Wiring

The buzzer is connected to digital pin **D8**.

### Connection

```text
Arduino D8
    |
    v
Buzzer
    |
    v
GND
```

### Connection Table

| Buzzer Pin       | Arduino UNO |
| ---------------- | ----------- |
| **Positive (+)** | D8          |
| **Negative (-)** | GND         |

The buzzer is activated during alert conditions.

---

# 15. Power Connections

The Arduino UNO provides the **5 V supply** for the simulated peripherals.

### 5V Distribution

```text
Arduino 5V
    |
    +---- Potentiometer VCC
    |
    +---- LCD VCC
    |
    +---- OLED VCC
```

### Common Ground

All devices share a common ground:

```text
Arduino GND
    |
    +---- Potentiometer GND
    |
    +---- LCD GND
    |
    +---- OLED GND
    |
    +---- Green LED GND
    |
    +---- Red LED GND
    |
    +---- Buzzer GND
```

---

# 16. Complete System Connection

```text
                       +----------------+
                       | Potentiometer  |
                       |   Simulated    |
                       |      BPM       |
                       +-------+--------+
                               |
                              SIG
                               |
                               v
                              A0
                               |
                       +-------+-------+
                       |               |
                       |  Arduino UNO  |
                       |               |
                       +-------+-------+
                               |
                    +----------+----------+
                    |                     |
                   A4                    A5
                   SDA                   SCL
                    |                     |
              +-----+------+        +-----+------+
              |            |        |            |
              v            v        v            v
        +-----------+             +-----------+
        | LCD 0x27  |             | OLED 0x3C |
        +-----------+             +-----------+


             D9
              |
          220 Ω
              |
              v
         Green LED
              |
             GND


             D10
              |
          220 Ω
              |
              v
          Red LED
              |
             GND


             D8
              |
              v
           Buzzer
              |
             GND
```

---

# 17. BPM Classification

The firmware uses the following **educational demonstration thresholds**:

```text
BPM < 50
    -> LOW ALERT

50 <= BPM <= 100
    -> NORMAL

BPM > 100
    -> HIGH ALERT
```

### Boundary Behavior

| BPM | State      |
| --: | ---------- |
|  40 | LOW ALERT  |
|  49 | LOW ALERT  |
|  50 | NORMAL     |
|  75 | NORMAL     |
| 100 | NORMAL     |
| 101 | HIGH ALERT |
| 140 | HIGH ALERT |

> **Note:** These thresholds are software demonstration values only. They must **not** be interpreted as medical diagnostic thresholds.

---

# 18. Heartbeat Timing

The firmware converts BPM into a simulated heartbeat interval.

### Formula

```text
interval_ms = 60000 / BPM
```

### Examples

| BPM | Heartbeat Interval |
| --: | -----------------: |
|  40 |            1500 ms |
|  50 |            1200 ms |
|  60 |            1000 ms |
|  75 |             800 ms |
| 100 |             600 ms |
| 120 |             500 ms |
| 140 |           ≈ 428 ms |

This allows the firmware to simulate periodic heartbeat events.

---

# 19. System State Outputs

| State        | Green LED | Red LED | Buzzer   |
| ------------ | --------- | ------- | -------- |
| INIT         | OFF       | OFF     | OFF      |
| WAITING      | OFF       | OFF     | OFF      |
| NORMAL       | ON        | OFF     | OFF      |
| LOW ALERT    | OFF       | ON      | Periodic |
| HIGH ALERT   | OFF       | ON      | Periodic |
| SENSOR ERROR | OFF       | OFF     | Optional |

---

# 20. Signal Flow

The complete signal-processing flow is:

```text
Potentiometer
      |
      v
Analog Voltage
      |
      v
Arduino ADC
      |
      v
ADC Value
      |
      v
ADC -> BPM Mapping
      |
      v
Simulated BPM
      |
      v
Heartbeat Interval
      |
      v
BPM Calculation
      |
      v
State Machine
      |
      +-----------------------+
      |                       |
      v                       v
Display Manager          Alert Manager
      |                       |
   +--+--+                +---+---+---+
   |     |                |       |   |
   v     v                v       v   v
  LCD   OLED            Green    Red Buzzer
                         LED      LED
```

---

# 21. Wokwi Simulation

The circuit is simulated using **Wokwi**.

The simulation allows the following functionality to be tested:

* ADC input
* BPM conversion
* Heartbeat timing
* I2C communication
* LCD output
* OLED output
* LED alerts
* Buzzer alerts
* Serial diagnostics
* State transitions

The potentiometer provides a convenient way to test multiple BPM conditions without requiring a physical pulse sensor.

---

# 22. Hardware Limitations

This prototype does **not** contain a physiological pulse sensor.

Therefore:

```text
Potentiometer ≠ Heartbeat Sensor
```

The potentiometer only provides a controllable analog input for software testing.

The system does **not** implement:

* ECG acquisition
* Optical pulse sensing
* Pulse waveform filtering
* Motion artifact rejection
* Clinical validation
* Medical alarm certification

---

# 23. Future Hardware Version

A future hardware version can replace the potentiometer with an actual pulse-sensing front end.

### Current Prototype

```text
Potentiometer
      |
      v
     A0
      |
      v
ADC
      |
      v
BPM Engine
```

### Potential Hardware Architecture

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
Digital Filter
      |
      v
Peak Detector
      |
      v
BPM Engine
      |
      v
State Machine
      |
      +------------------+
      |                  |
      v                  v
 Display System      Alert System
```

The remaining display and alert architecture can remain largely unchanged.

---

# 24. Safety Disclaimer

This project is an **educational embedded-systems prototype**.

It is **NOT a medical device**.

It must not be used for:

* Medical diagnosis
* Patient monitoring
* Emergency decisions
* Clinical measurements
* Treatment decisions

A real medical monitoring product would require appropriate:

* Hardware validation
* Software validation
* Safety engineering
* Testing
* Clinical evaluation
* Regulatory approval

---

# 25. Quick Wiring Reference

For quick hardware/simulation setup:

| Component         | Connection              |
| ----------------- | ----------------------- |
| Potentiometer VCC | 5V                      |
| Potentiometer SIG | A0                      |
| Potentiometer GND | GND                     |
| LCD VCC           | 5V                      |
| LCD GND           | GND                     |
| LCD SDA           | A4                      |
| LCD SCL           | A5                      |
| OLED VCC          | 5V                      |
| OLED GND          | GND                     |
| OLED SDA          | A4                      |
| OLED SCL          | A5                      |
| Green LED         | D9 → 220 Ω → LED → GND  |
| Red LED           | D10 → 220 Ω → LED → GND |
| Buzzer +          | D8                      |
| Buzzer -          | GND                     |

### I2C Addresses

```text
LCD  -> 0x27
OLED -> 0x3C
```

### Main GPIO Summary

```text
A0  -> Potentiometer
A4  -> I2C SDA
A5  -> I2C SCL
D8  -> Buzzer
D9  -> Green LED
D10 -> Red LED
```

---

## Engineering Summary

```text
Input
  ↓
Potentiometer
  ↓
Arduino UNO ADC (A0)
  ↓
ADC-to-BPM Mapping
  ↓
BPM Classification
  ↓
State Machine
  ↓
+-----------------------+
|                       |
v                       v
I2C Displays        Alert Outputs
|                       |
+-- LCD 0x27            +-- Green LED
+-- OLED 0x3C           +-- Red LED
                        +-- Buzzer
```

This wiring architecture provides a clear separation between **input acquisition, signal processing, state classification, display management, and alert generation**, making the prototype suitable for embedded-systems learning, Wokwi simulation, GitHub documentation, and technical demonstration.
