#include "serial_link.h"
#include <stdio.h>
#include <string.h>

namespace serial_link
{
size_t formatTelemetry(const AxesSnapshot &s, char *buffer, size_t size)
{
  const int written = snprintf(
      buffer, size, "T,%lu,%ld,%u,%u,%u,%u,%u,%u,%u\n",
      static_cast<unsigned long>(s.timestampMs),
      static_cast<long>(s.wheel.encoderCount),
      static_cast<unsigned>(s.wheel.hidValue),
      static_cast<unsigned>(s.accelerator.raw),
      static_cast<unsigned>(s.accelerator.filtered),
      static_cast<unsigned>(s.accelerator.hidValue),
      static_cast<unsigned>(s.brake.raw),
      static_cast<unsigned>(s.brake.filtered),
      static_cast<unsigned>(s.brake.hidValue));

  if (written < 0)
  {
    return 0;
  }

  return static_cast<size_t>(written) < size ? static_cast<size_t>(written) : size - 1;
}

Command parseCommand(const char *line)
{
  if (strcmp(line, "ZERO") == 0)
  {
    return Command::ZeroWheel;
  }

  if (strcmp(line, "TELEM ON") == 0)
  {
    return Command::TelemetryOn;
  }

  if (strcmp(line, "TELEM OFF") == 0)
  {
    return Command::TelemetryOff;
  }

  return Command::None;
}
}
