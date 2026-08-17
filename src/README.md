# Modular Firmware

This directory contains the modular firmware implementation.

## Modules

### main

Application entry point and scheduler.

### bpm

BPM calculation and heartbeat timing.

### input

ADC/potentiometer input acquisition.

### alerts

Green LED, red LED and buzzer control.

### display

LCD and OLED interface.

### diagnostics

Serial diagnostic output.

### system

System-state machine.

## Architecture

Input
↓
BPM Engine
↓
State Machine
↓
Alert Manager
↓
Display / Diagnostics