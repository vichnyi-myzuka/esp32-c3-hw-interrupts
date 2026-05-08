#include <Arduino.h>
#include "withStateDebounce.h"

namespace WithStateDebounce
{
    constexpr uint8_t BUTTON_PIN = 0;
    constexpr uint32_t DEBOUNCE_TIME = 100;
    volatile bool buttonPressed = false;
    uint32_t lastButtonPressTime = 0;
    uint32_t counter = 0;

    IRAM_ATTR void onButtonPress()
    {
        buttonPressed = true;
    }

    void setup()
    {
        Serial.begin(115200);
        Serial.println("WithStateDebounce");
        pinMode(BUTTON_PIN, INPUT);
        attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onButtonPress, RISING);
    }

    void loop()
    {
        const uint32_t currentTime = millis();
        const uint32_t timeSinceLastPress = currentTime - lastButtonPressTime;

        if (buttonPressed & timeSinceLastPress < DEBOUNCE_TIME)
        {
            buttonPressed = false;
            return;
        }

        if (buttonPressed && digitalRead(BUTTON_PIN) == HIGH && timeSinceLastPress >= DEBOUNCE_TIME)
        {
            lastButtonPressTime = millis();
            Serial.println(++counter);
            buttonPressed = false;
        }
    }
}