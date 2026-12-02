#pragma once

#include <stdint.h>

struct WheelSample
{
  int32_t encoderCount;
  uint16_t hidValue;
};

struct PedalSample
{
  uint16_t raw;
  uint16_t filtered;
  uint8_t hidValue;
};

struct AxesSnapshot
{
  uint32_t timestampMs;
  WheelSample wheel;
  PedalSample accelerator;
  PedalSample brake;
};

enum class Command : uint8_t
{
  None = 0,
  ZeroWheel,
  TelemetryOn,
  TelemetryOff
};
