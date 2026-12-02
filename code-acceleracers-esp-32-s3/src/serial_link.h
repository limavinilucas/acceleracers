#pragma once

#include <stddef.h>
#include "types.h"

namespace serial_link
{
size_t formatTelemetry(const AxesSnapshot &snapshot, char *buffer, size_t size);
Command parseCommand(const char *line);
}
