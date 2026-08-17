
# System Architecture

## 1. Overview

The system follows a layered embedded architecture.

```text
                    HARDWARE
                       |
                       v
              +----------------+
              | Input Manager  |
              +----------------+
                       |
                       v
              +----------------+
              |   BPM Engine   |
              +----------------+
                       |
                       v
              +----------------+
              | State Machine  |
              +----------------+
                    /     \
                   /       \
                  v         v
        +-------------+   +-------------+
        | Alert       |   | Display     |
        | Manager     |   | Manager     |
        +-------------+   +-------------+
              |                 |
              v                 v
        LEDs / Buzzer      LCD / OLED

                       |
                       v
                Diagnostics
                       |
                       v
                  Serial Port