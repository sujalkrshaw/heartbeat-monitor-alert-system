# Interview Preparation

## 1. Explain your project.

I built an Arduino-based heartbeat monitoring prototype. It acquires a hobby pulse-sensor signal, filters and tracks the signal baseline, detects heartbeat threshold crossings, measures the time between valid beats, converts that interval to BPM, smooths recent measurements, and compares the BPM with configurable educational thresholds. The result is shown on a 16x2 LCD, while LEDs and a buzzer provide status feedback.

## 2. How do you calculate BPM?

BPM is calculated using:

`BPM = 60000 / beat_interval_ms`

For example, a 750 ms interval corresponds to approximately 80 BPM.

## 3. Why use a moving average?

Individual beat intervals can be affected by noise and imperfect peak detection. Averaging several recent intervals reduces short-term jitter and gives a more stable displayed BPM.

## 4. Why is a refractory period necessary?

A heartbeat waveform can remain above a detection threshold for multiple samples. Without a refractory period, one heartbeat could be counted multiple times. The refractory period prevents immediate duplicate detections.

## 5. Why do you track a baseline?

The raw sensor signal can drift due to finger pressure, sensor placement, and ambient conditions. A slowly changing baseline helps separate the pulsatile component from slow DC changes.

## 6. Why use `millis()` instead of long `delay()` calls?

`millis()` allows the firmware to perform periodic tasks without blocking the main loop. This is useful when sensor sampling, display updates, serial logging, and alert handling must happen concurrently.

## 7. What are the main sources of error?

Motion artifacts, poor sensor contact, ambient optical interference, sensor saturation, electrical noise, and inappropriate detection thresholds can all affect BPM accuracy.

## 8. Why are your thresholds not medical thresholds?

This is an educational prototype with no clinical validation. Heart-rate interpretation depends on context, and the project's thresholds are only intended to demonstrate embedded decision logic.

## 9. How would you improve this project?

I would move to an ESP32 with a MAX30102, implement better PPG filtering and signal-quality detection, add timestamped data logging, and optionally transmit data over BLE/Wi-Fi. I would also validate the algorithm against a trusted reference under controlled conditions before making any health-related claims.

## 10. What did you learn?

I learned how to integrate a sensor with a microcontroller, sample and process a real-time signal, detect events using timing logic, calculate a meaningful parameter from sensor data, drive a user interface and alerts, test edge cases, and document an embedded system as reproducible engineering work.


## Q11. Why did you use a potentiometer?

The potentiometer provides a simple controllable analog signal for simulation.

It allows different BPM conditions to be reproduced without requiring a real pulse sensor.

---

## Q12. What ADC resolution does the Arduino UNO have?

The Arduino UNO uses a 10-bit ADC.

---