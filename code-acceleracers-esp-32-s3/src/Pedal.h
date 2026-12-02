#pragma once

#include "config.h"
#include "types.h"

class Pedal
{
public:
  explicit Pedal(const PedalConfig &config);
  void begin();
  PedalSample read();

private:
  uint16_t readMedian() const;
  uint8_t toHid(int filtered) const;

  const PedalConfig &config_;
  float ema_;
  bool initialized_;
};
