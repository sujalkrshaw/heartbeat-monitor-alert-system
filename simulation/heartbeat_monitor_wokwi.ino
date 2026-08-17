/*
 * Wokwi Simulation Version
 * Heartbeat Monitor with Alert System
 *
 * The potentiometer represents a simulated heart-rate control.
 * Turn the knob to select a target BPM from approximately 40-160.
 * The firmware generates synthetic beat events at that rate and
 * runs the same BPM/threshold/display/alert concepts.
 *
 * This is a SOFTWARE SIMULATION of the heartbeat source, not a
 * physical pulse-sensor model.
 *
 * EDUCATIONAL PROTOTYPE ONLY:
 * Not a medical diagnostic device.
 */

#include <LiquidCrystal.h>

const uint8_t SIM_CONTROL_PIN = A0;
const uint8_t GREEN_LED = 6;
const uint8_t RED_LED   = 7;
const uint8_t BUZZER    = 8;

LiquidCrystal lcd(12, 11, 10, 9, 5, 4);

const float LOW_BPM  = 50.0;   // Demonstration threshold only
const float HIGH_BPM = 100.0;  // Demonstration threshold only

unsigned long lastBeatMs = 0;
unsigned long lastDisplayMs = 0;
unsigned long lastSerialMs = 0;
unsigned long beatIntervalMs = 1000;

float bpm = 0;
float intervalHistory[5] = {0, 0, 0, 0, 0};
uint8_t historyCount = 0;
uint8_t historyIndex = 0;

bool started = false;

float averageInterval() {
  if (historyCount == 0) return 0;

  float sum = 0;
  for (uint8_t i = 0; i < historyCount; i++) {
    sum += intervalHistory[i];
  }
  return sum / historyCount;
}

void addInterval(float intervalMs) {
  intervalHistory[historyIndex] = intervalMs;
  historyIndex = (historyIndex + 1) % 5;

  if (historyCount < 5) historyCount++;

  float avg = averageInterval();
  if (avg > 0) bpm = 60000.0 / avg;
}

const char* getStatus() {
  if (!started || bpm <= 0) return "WAIT";
  if (bpm < LOW_BPM) return "LOW";
  if (bpm > HIGH_BPM) return "HIGH";
  return "NORMAL";
}

void updateOutputs() {
  const char* status = getStatus();

  if (status == "NORMAL") {
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    noTone(BUZZER);
  } else if (status == "LOW" || status == "HIGH") {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);

    if ((millis() / 500) % 2 == 0) tone(BUZZER, 1800);
    else noTone(BUZZER);
  } else {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, LOW);
    noTone(BUZZER);
  }
}

void updateDisplay() {
  if (millis() - lastDisplayMs < 250) return;
  lastDisplayMs = millis();

  lcd.setCursor(0, 0);
  lcd.print("BPM: ");
  if (bpm > 0) {
    if (bpm < 100) lcd.print(" ");
    if (bpm < 10) lcd.print(" ");
    lcd.print(bpm, 1);
  } else {
    lcd.print("---");
  }
  lcd.print("        ");

  lcd.setCursor(0, 1);
  lcd.print("STATUS: ");
  lcd.print(getStatus());
  lcd.print("       ");
}

void setup() {
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  Serial.begin(115200);

  lcd.begin(16, 2);
  lcd.clear();
  lcd.print("Wokwi Simulation");
  lcd.setCursor(0, 1);
  lcd.print("Set BPM with POT");
  delay(1200);
  lcd.clear();

  lastBeatMs = millis();
}

void loop() {
  int control = analogRead(SIM_CONTROL_PIN);

  // Map potentiometer to an educational simulation range.
  float targetBpm = map(control, 0, 1023, 40, 160);
  beatIntervalMs = (unsigned long)(60000.0 / targetBpm);

  unsigned long now = millis();

  if (now - lastBeatMs >= beatIntervalMs) {
    unsigned long measuredInterval = now - lastBeatMs;
    lastBeatMs = now;
    started = true;

    // Feed the measured simulated beat interval into the BPM algorithm.
    addInterval((float)measuredInterval);
  }

  updateOutputs();
  updateDisplay();

  if (millis() - lastSerialMs >= 500) {
    lastSerialMs = millis();

    Serial.print("sim_target_bpm=");
    Serial.print(targetBpm, 1);
    Serial.print(", measured_bpm=");
    Serial.print(bpm, 1);
    Serial.print(", interval_ms=");
    Serial.print(beatIntervalMs);
    Serial.print(", status=");
    Serial.println(getStatus());
  }
}
