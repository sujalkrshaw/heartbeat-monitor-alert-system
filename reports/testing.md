# Testing Report

# Heartbeat Monitor & Alert Embedded System

---

## 1. Purpose

The purpose of testing is to verify that the embedded system:

1. reads the analog input;
2. converts the input to a simulated BPM;
3. generates heartbeat timing;
4. classifies the BPM;
5. controls the LEDs;
6. controls the buzzer;
7. updates the LCD;
8. updates the OLED;
9. reports diagnostics through Serial;
10. communicates correctly over I2C.

---

# 2. Test Environment

## Hardware

```text
Arduino UNO
Potentiometer
16x2 I2C LCD
SSD1306 OLED
Red LED
Green LED
Buzzer