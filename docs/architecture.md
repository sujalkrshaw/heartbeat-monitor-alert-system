
# System Architecture

## 1. Overview

The system follows a layered embedded architecture.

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
                     
                       v
                  Serial Port
