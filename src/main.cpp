#include <Arduino.h>
#include "configuration.h"

#include "withoutDebounce.h"
#include "withDebounce.h"
#include "withStateDebounce.h"
#include "withPollingDebounce.h"

void setup()
{
  switch (MODE)
  {
  case Mode::WITHOUT_DEBOUNCE:
    WithoutDebounce::setup();
    break;
  case Mode::WITH_DEBOUNCE:
    WithDebounce::setup();
    break;
  case Mode::WITH_STATE_DEBOUNCE:
    WithStateDebounce::setup();
    break;
  case Mode::WITH_POLLING_DEBOUNCE:
    WithPollingDebounce::setup();
    break;
  default:
    break;
  }
}

void loop()
{
  switch (MODE)
  {
  case Mode::WITHOUT_DEBOUNCE:
    WithoutDebounce::loop();
    break;
  case Mode::WITH_DEBOUNCE:
    WithDebounce::loop();
    break;
  case Mode::WITH_STATE_DEBOUNCE:
    WithStateDebounce::loop();
    break;
  case Mode::WITH_POLLING_DEBOUNCE:
    WithPollingDebounce::loop();
    break;
  default:
    break;
  }
}