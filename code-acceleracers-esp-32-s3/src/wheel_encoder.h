#pragma once

#include <ESP32Encoder.h>
#include "types.h"

class WheelEncoder
{
public:
  void begin();
  void zero();
  WheelSample read();

private:
  ESP32Encoder encoder_;
};
