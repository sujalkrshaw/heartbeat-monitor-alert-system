#include "display.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

DisplayManager::DisplayManager()
    : lcd(
        0x27,
        16,
        2
      ),

      oled(
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        &Wire,
        -1
      ),

      lcdAvailable(false),

      oledAvailable(false)
{
}

bool DisplayManager::begin()
{
    // -----------------------------
    // LCD
    // -----------------------------

    lcd.init();

    lcd.backlight();

    lcdAvailable = true;


    // -----------------------------
    // OLED
    // -----------------------------

    oledAvailable =
        oled.begin(
            SSD1306_SWITCHCAPVCC,
            0x3C
        );


    if (oledAvailable)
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

        oled.display();
    }

    return (
        lcdAvailable ||
        oledAvailable
    );
}

void DisplayManager::update(
    uint16_t bpm,
    uint16_t setBpm,
    SystemState state
)
{
    const char* status;


    switch (state)
    {
        case SystemState::NORMAL:

            status = "NORMAL";

            break;


        case SystemState::LOW_ALERT:

            status = "LOW ALERT";

            break;


        case SystemState::HIGH_ALERT:

            status = "HIGH ALERT";

            break;


        case SystemState::SENSOR_ERROR:

            status = "SENSOR ERROR";

            break;


        default:

            status = "WAITING";

            break;
    }


    // -----------------------------
    // LCD
    // -----------------------------

    if (lcdAvailable)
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

        if (bpm > 0)
        {
            lcd.print(bpm);
        }
        else
        {
            lcd.print("--");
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

        lcd.print(status);
    }


    // -----------------------------
    // OLED
    // -----------------------------

    if (oledAvailable)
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


        if (bpm > 0)
        {
            oled.println(bpm);
        }
        else
        {
            oled.println("--");
        }


        oled.setTextSize(1);

        oled.setCursor(
            0,
            43
        );

        oled.print(
            "STATUS: "
        );

        oled.println(status);


        oled.setCursor(
            0,
            56
        );

        oled.print(
            "SET:"
        );

        oled.print(setBpm);

        oled.print(
            " BPM"
        );


        oled.display();
    }
}

bool DisplayManager::lcdOk() const
{
    return lcdAvailable;
}

bool DisplayManager::oledOk() const
{
    return oledAvailable;
}