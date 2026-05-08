#include <Arduino.h>
#include "withoutDebounce.h"

namespace WithoutDebounce
{
    constexpr uint8_t BUTTON_PIN = 0;
    volatile uint16_t counter = 0;
    volatile bool buttonPressed = false;

    void IRAM_ATTR onButtonPress()
    {
        buttonPressed = true;
        counter++;
    }

    void setup()
    {
        Serial.begin(115200);
        Serial.println("WithoutDebounce");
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