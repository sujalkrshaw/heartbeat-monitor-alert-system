/*
  ================================================================
       HEARTBEAT MONITOR & ALERT SYSTEM
       REAL HARDWARE VERSION
  ================================================================

  Platform:
    Arduino UNO / ATmega328P

  Current input:
    Potentiometer used as a simulated BPM control.

  Pin Configuration:
    A0  -> Potentiometer SIG

    A4  -> I2C SDA
    A5  -> I2C SCL

    D8  -> Buzzer
    D9  -> Green LED
    D10 -> Red LED

  I2C Devices:
    LCD  = 0x27
    OLED = 0x3C

  Educational embedded-systems prototype.
  NOT a medical device.
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ================================================================
// PIN DEFINITIONS
// ================================================================

#define POT_PIN A0

#define BUZZER_PIN 8
#define GREEN_LED_PIN 9
#define RED_LED_PIN 10

// ================================================================
// I2C
// ================================================================

#define LCD_ADDRESS 0x27
#define OLED_ADDRESS 0x3C

// ================================================================
// OLED
// ================================================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 oled(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

LiquidCrystal_I2C lcd(
  LCD_ADDRESS,
  16,
  2
);

// ================================================================
// VARIABLES
// ================================================================

uint16_t adcValue = 0;

uint16_t setBpm = 40;

uint16_t measuredBpm = 0;

uint32_t beatInterval = 0;

uint32_t lastBeat = 0;

uint32_t lastDisplay = 0;

uint32_t lastSerial = 0;

uint32_t lastBuzzer = 0;

bool buzzerState = false;

// ================================================================
// STATES
// ================================================================

enum SystemState
{
  WAITING,
  LOW_ALERT,
  NORMAL,
  HIGH_ALERT
};

SystemState state = WAITING;

// ================================================================
// SETUP
// ================================================================

void setup()
{
  Serial.begin(115200);

  pinMode(
    POT_PIN,
    INPUT
  );

  pinMode(
    BUZZER_PIN,
    OUTPUT
  );

  pinMode(
    GREEN_LED_PIN,
    OUTPUT
  );

  pinMode(
    RED_LED_PIN,
    OUTPUT
  );

  digitalWrite(
    GREEN_LED_PIN,
    LOW
  );

  digitalWrite(
    RED_LED_PIN,
    LOW
  );

  noTone(
    BUZZER_PIN
  );

  Wire.begin();

  // LCD
  lcd.init();
  lcd.backlight();

  // OLED
  if (
    oled.begin(
      SSD1306_SWITCHCAPVCC,
      OLED_ADDRESS
    )
  )
  {
    oled.clearDisplay();

    oled.setTextColor(
      SSD1306_WHITE
    );

    oled.setTextSize(1);

    oled.setCursor(0, 0);

    oled.println(
      "HEARTBEAT MONITOR"
    );

    oled.display();
  }

  lastBeat = millis();

  Serial.println();
  Serial.println(
    F("========================================")
  );

  Serial.println(
    F(" HEARTBEAT MONITOR & ALERT SYSTEM")
  );

  Serial.println(
    F("========================================")
  );

  Serial.println(
    F("Educational embedded prototype")
  );

  Serial.println(
    F("NOT A MEDICAL DEVICE")
  );

  Serial.println();

  Serial.println(
    F("Input  : Potentiometer / A0")
  );

  Serial.println(
    F("LCD    : 0x27")
  );

  Serial.println(
    F("OLED   : 0x3C")
  );

  Serial.println(
    F("Buzzer : D8")
  );

  Serial.println(
    F("Green  : D9")
  );

  Serial.println(
    F("Red    : D10")
  );

  Serial.println();

  Serial.println(
    F("SYSTEM READY")
  );
}

// ================================================================
// LOOP
// ================================================================

void loop()
{
  uint32_t now = millis();

  // ------------------------------------------------
  // Read ADC
  // ------------------------------------------------

  adcValue = analogRead(
    POT_PIN
  );

  // ------------------------------------------------
  // Convert ADC to simulated BPM
  // 0-1023 -> 40-140 BPM
  // ------------------------------------------------

  setBpm = map(
    adcValue,
    0,
    1023,
    40,
    140
  );

  setBpm = constrain(
    setBpm,
    40,
    140
  );

  // ------------------------------------------------
  // Simulated heartbeat interval
  // ------------------------------------------------

  uint32_t targetInterval =
    60000UL / setBpm;

  // ------------------------------------------------
  // Generate heartbeat
  // ------------------------------------------------

  if (
    now - lastBeat >= targetInterval
  )
  {
    beatInterval =
      now - lastBeat;

    lastBeat = now;

    if (beatInterval > 0)
    {
      measuredBpm =
        60000UL / beatInterval;

      measuredBpm =
        constrain(
          measuredBpm,
          40,
          140
        );

      Serial.print(
        F("BEAT | Interval=")
      );

      Serial.print(
        beatInterval
      );

      Serial.print(
        F(" ms | BPM=")
      );

      Serial.println(
        measuredBpm
      );
    }
  }

  // ------------------------------------------------
  // Classify BPM
  // ------------------------------------------------

  classifyBpm();

  // ------------------------------------------------
  // Update alerts
  // ------------------------------------------------

  updateAlerts(
    now
  );

  // ------------------------------------------------
  // Display
  // ------------------------------------------------

  if (
    now - lastDisplay >= 250
  )
  {
    lastDisplay = now;

    updateLCD();

    updateOLED();
  }

  // ------------------------------------------------
  // Serial diagnostics
  // ------------------------------------------------

  if (
    now - lastSerial >= 1000
  )
  {
    lastSerial = now;

    printStatus();
  }
}

// ================================================================
// BPM CLASSIFICATION
// ================================================================

void classifyBpm()
{
  if (measuredBpm == 0)
  {
    state = WAITING;
  }

  else if (measuredBpm < 50)
  {
    state = LOW_ALERT;
  }

  else if (measuredBpm > 100)
  {
    state = HIGH_ALERT;
  }

  else
  {
    state = NORMAL;
  }
}

// ================================================================
// ALERT CONTROL
// ================================================================

void updateAlerts(
  uint32_t now
)
{
  if (state == NORMAL)
  {
    digitalWrite(
      GREEN_LED_PIN,
      HIGH
    );

    digitalWrite(
      RED_LED_PIN,
      LOW
    );

    noTone(
      BUZZER_PIN
    );

    buzzerState = false;
  }

  else if (
    state == LOW_ALERT ||
    state == HIGH_ALERT
  )
  {
    digitalWrite(
      GREEN_LED_PIN,
      LOW
    );

    digitalWrite(
      RED_LED_PIN,
      HIGH
    );

    if (
      now - lastBuzzer >= 500
    )
    {
      lastBuzzer = now;

      buzzerState =
        !buzzerState;

      if (buzzerState)
      {
        tone(
          BUZZER_PIN,
          2000
        );
      }
      else
      {
        noTone(
          BUZZER_PIN
        );
      }
    }
  }

  else
  {
    digitalWrite(
      GREEN_LED_PIN,
      LOW
    );

    digitalWrite(
      RED_LED_PIN,
      LOW
    );

    noTone(
      BUZZER_PIN
    );

    buzzerState = false;
  }
}

// ================================================================
// LCD
// ================================================================

void updateLCD()
{
  lcd.setCursor(
    0,
    0
  );

  lcd.print(
    "BPM:            "
  );

  lcd.setCursor(
    4,
    0
  );

  if (measuredBpm > 0)
  {
    lcd.print(
      measuredBpm
    );
  }
  else
  {
    lcd.print(
      "--"
    );
  }

  lcd.setCursor(
    0,
    1
  );

  lcd.print(
    "                "
  );

  lcd.setCursor(
    0,
    1
  );

  switch (state)
  {
    case WAITING:
      lcd.print(
        "WAITING"
      );
      break;

    case LOW_ALERT:
      lcd.print(
        "LOW ALERT"
      );
      break;

    case NORMAL:
      lcd.print(
        "NORMAL"
      );
      break;

    case HIGH_ALERT:
      lcd.print(
        "HIGH ALERT"
      );
      break;
  }
}

// ================================================================
// OLED
// ================================================================

void updateOLED()
{
  oled.clearDisplay();

  oled.setTextColor(
    SSD1306_WHITE
  );

  oled.setTextSize(1);

  oled.setCursor(
    0,
    0
  );

  oled.println(
    "HEARTBEAT MONITOR"
  );

  oled.drawLine(
    0,
    10,
    127,
    10,
    SSD1306_WHITE
  );

  oled.setTextSize(2);

  oled.setCursor(
    0,
    18
  );

  oled.print(
    "BPM:"
  );

  if (measuredBpm > 0)
  {
    oled.println(
      measuredBpm
    );
  }
  else
  {
    oled.println(
      "--"
    );
  }

  oled.setTextSize(1);

  oled.setCursor(
    0,
    43
  );

  oled.print(
    "STATUS: "
  );

  switch (state)
  {
    case WAITING:
      oled.println(
        "WAITING"
      );
      break;

    case LOW_ALERT:
      oled.println(
        "LOW ALERT"
      );
      break;

    case NORMAL:
      oled.println(
        "NORMAL"
      );
      break;

    case HIGH_ALERT:
      oled.println(
        "HIGH ALERT"
      );
      break;
  }

  oled.setCursor(
    0,
    56
  );

  oled.print(
    "SET:"
  );

  oled.print(
    setBpm
  );

  oled.print(
    " BPM"
  );

  oled.display();
}

// ================================================================
// SERIAL STATUS
// ================================================================

void printStatus()
{
  Serial.println();

  Serial.println(
    F("========== STATUS ==========")
  );

  Serial.print(
    F("ADC       : ")
  );

  Serial.println(
    adcValue
  );

  Serial.print(
    F("Set BPM   : ")
  );

  Serial.println(
    setBpm
  );

  Serial.print(
    F("BPM       : ")
  );

  Serial.println(
    measuredBpm
  );

  Serial.print(
    F("Interval  : ")
  );

  Serial.print(
    beatInterval
  );

  Serial.println(
    F(" ms")
  );

  Serial.print(
    F("State     : ")
  );

  switch (state)
  {
    case WAITING:
      Serial.println(
        F("WAITING")
      );
      break;

    case LOW_ALERT:
      Serial.println(
        F("LOW ALERT")
      );
      break;

    case NORMAL:
      Serial.println(
        F("NORMAL")
      );
      break;

    case HIGH_ALERT:
      Serial.println(
        F("HIGH ALERT")
      );
      break;
  }

  Serial.print(
    F("Green LED : ")
  );

  Serial.println(
    state == NORMAL
      ? F("ON")
      : F("OFF")
  );

  Serial.print(
    F("Red LED   : ")
  );

  Serial.println(
    state == LOW_ALERT ||
    state == HIGH_ALERT
      ? F("ON")
      : F("OFF")
  );

  Serial.print(
    F("Buzzer    : ")
  );

  Serial.println(
    buzzerState
      ? F("ON")
      : F("OFF")
  );

  Serial.println(
    F("============================")
  );
}