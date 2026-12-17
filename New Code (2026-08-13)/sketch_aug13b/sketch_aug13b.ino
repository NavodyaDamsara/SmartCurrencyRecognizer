#include <Arduino.h>
#include <DFRobotDFPlayerMini.h>

// =====================================================
// DFPlayer Mini
// =====================================================

HardwareSerial dfSerial(2);
DFRobotDFPlayerMini player;

#define DF_RX 16
#define DF_TX 17

// =====================================================
// Push Button
// =====================================================

#define BUTTON_PIN 4

bool lastButtonState = HIGH;


// =====================================================
// SETUP
// =====================================================

void setup()
{
    // USB Serial
    Serial.begin(115200);

    delay(1000);

    Serial.println();
    Serial.println("================================");
    Serial.println("   SMART CURRENCY RECOGNITION");
    Serial.println("================================");
    Serial.println("ESP32 + Laptop Camera + DFPlayer");
    Serial.println("================================");

    // -------------------------------------------------
    // Button
    // -------------------------------------------------

    pinMode(BUTTON_PIN, INPUT_PULLUP);

    Serial.println("Button initialized.");


    // -------------------------------------------------
    // DFPlayer Serial
    // -------------------------------------------------

    dfSerial.begin(
        9600,
        SERIAL_8N1,
        DF_RX,
        DF_TX
    );

    delay(1000);


    // -------------------------------------------------
    // DFPlayer
    // -------------------------------------------------

    Serial.println("Connecting to DFPlayer...");

    if (!player.begin(dfSerial))
    {
        Serial.println("DFPlayer NOT detected!");
        Serial.println("Check:");
        Serial.println("TX -> GPIO 16");
        Serial.println("RX -> GPIO 17");
        Serial.println("VCC -> 5V");
        Serial.println("GND -> GND");
    }
    else
    {
        Serial.println("DFPlayer Ready!");

        player.volume(25);

        Serial.println("DFPlayer Volume: 25");
    }


    // -------------------------------------------------
    // System Ready
    // -------------------------------------------------

    Serial.println();
    Serial.println("================================");
    Serial.println("System Ready!");
    Serial.println("Press the button...");
    Serial.println("================================");
    Serial.println();
}


// =====================================================
// PLAY CURRENCY
// =====================================================

void playCurrency(String currency)
{
    currency.trim();

    if (currency == "20")
    {
        Serial.println("Playing: 20 LKR");
        player.play(2);
    }

    else if (currency == "50")
    {
        Serial.println("Playing: 50 LKR");
        player.play(1);
    }

    else if (currency == "100")
    {
        Serial.println("Playing: 100 LKR");
        player.play(3);
    }

    else if (currency == "500")
    {
        Serial.println("Playing: 500 LKR");
        player.play(4);
    }

    else if (currency == "1000")
    {
        Serial.println("Playing: 1000 LKR");
        player.play(5);
    }

    else if (currency == "5000")
    {
        Serial.println("Playing: 5000 LKR");
        player.play(6);
    }

    else
    {
        Serial.print("Unknown currency: ");
        Serial.println(currency);
    }
}


// =====================================================
// LOOP
// =====================================================

void loop()
{
    // =================================================
    // 1. CHECK PUSH BUTTON
    // =================================================

    bool buttonState = digitalRead(BUTTON_PIN);


    // Button pressed
    if (
        buttonState == LOW &&
        lastButtonState == HIGH
    )
    {
        Serial.println("BUTTON PRESSED");

        // Send command to Python
        Serial.println("CAPTURE");

        delay(300);

        // Wait until button released
        while (digitalRead(BUTTON_PIN) == LOW)
        {
            delay(10);
        }

        Serial.println("Waiting...");
        Serial.println();
    }


    lastButtonState = buttonState;


    // =================================================
    // 2. RECEIVE CURRENCY FROM PYTHON
    // =================================================

    if (Serial.available())
    {
        String currency =
            Serial.readStringUntil('\n');

        currency.trim();


        if (currency.length() > 0)
        {
            Serial.print("Received currency: ");
            Serial.println(currency);

            playCurrency(currency);

            Serial.println();
            Serial.println("Waiting for next button press...");
        }
    }


    delay(10);
}