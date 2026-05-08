#include <Arduino.h>
#include "withPollingDebounce.h"

namespace WithPollingDebounce
{
    constexpr uint8_t BUTTON_PIN = 0;
    constexpr uint32_t DEBOUNCE_TIME = 100;
    constexpr uint32_t UPDATE_INTERVAL = 10;
    uint32_t lastButtonPressTime = 0;
    uint32_t counter = 0;
    bool buttonPressed = false;

    uint32_t lastUpdateTime = 0;

    void setup()
    {
        Serial.begin(115200);
        Serial.println("WithPollingDebounce");
        pinMode(BUTTON_PIN, INPUT);
    }

    void update()
    {
        const uint32_t currentTime = millis();
        const uint32_t timeSinceLastPress = currentTime - lastButtonPressTime;

        if (timeSinceLastPress < DEBOUNCE_TIME)
        {
            return;
        }

        if (digitalRead(BUTTON_PIN) == HIGH && !buttonPressed)
        {
            buttonPressed = true;
            lastButtonPressTime = currentTime;
            Serial.println(++counter);
        }

        if (digitalRead(BUTTON_PIN) == LOW && buttonPressed)
        {
            buttonPressed = false;
        }
    }

    void loop()
    {
        const uint32_t currentTime = millis();
        if (currentTime - lastUpdateTime < UPDATE_INTERVAL)
        {
            return;
        }
        lastUpdateTime = currentTime;
        update();
    }
}