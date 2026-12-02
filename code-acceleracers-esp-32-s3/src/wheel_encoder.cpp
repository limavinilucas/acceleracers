#include "wheel_encoder.h"
#include <Arduino.h>
#include "config.h"

void WheelEncoder::begin()
{
  ESP32Encoder::useInternalWeakPullResistors = puType::up;
  encoder_.attachFullQuad(cfg::encoderPinA, cfg::encoderPinB);
  encoder_.clearCount();
}

void WheelEncoder::zero()
{
  encoder_.clearCount();
}

WheelSample WheelEncoder::read()
{
  int64_t position = encoder_.getCount();

  if (cfg::invertWheel)
  {
    position = -position;
  }

  const int32_t count = static_cast<int32_t>(position);

  position = constrain(position, -cfg::wheelHalfCounts, cfg::wheelHalfCounts);

  const long shifted = static_cast<long>(position) + cfg::wheelHalfCounts;
  long value = map(shifted, 0, cfg::wheelMaxCounts, 0, cfg::hidWheelMax);
  value = constrain(value, 0, cfg::hidWheelMax);

  return WheelSample{count, static_cast<uint16_t>(value)};
}
