#include <Arduino.h>
#include "withDebounce.h"

namespace WithDebounce
{
    constexpr uint8_t BUTTON_PIN = 0;
    constexpr uint16_t DEBOUNCE_TIME = 50;
    volatile uint32_t lastButtonPressTime = 0;
    volatile bool buttonPressed = false;
    volatile uint32_t counter = 0;

    void IRAM_ATTR onButtonPress()
    {
        if (millis() - lastButtonPressTime < DEBOUNCE_TIME)
        {
            return;
        }
        lastButtonPressTime = millis();
        buttonPressed = true;
        counter++;
    }

    void setup()
    {
        Serial.begin(115200);
        Serial.println("WithDebounce");
        pinMode(BUTTON_PIN, INPUT);
        attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onButtonPress, RISING);
    }

    void loop()
    {
        if (buttonPressed)
        {
            Serial.println(counter);
            buttonPressed = false;
        }
    }
}