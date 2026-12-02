#pragma once

#include <stddef.h>
#include <stdint.h>

struct PedalConfig
{
  uint8_t pin;
  int rest;
  int deadzone;
  int maximum;
  bool invert;
  float emaAlpha;
};

namespace cfg
{
constexpr uint16_t usbVid = 0x046D;
constexpr uint16_t usbPid = 0xC29B;
constexpr const char *usbProductName = "G27_emu";
constexpr const char *usbManufacturerName = "Logitech";

constexpr uint8_t hidReportId = 0;
constexpr size_t hidReportSize = 11;
constexpr uint16_t hidWheelMax = 16383;

constexpr uint8_t encoderPinA = 4;
constexpr uint8_t encoderPinB = 5;

constexpr int encoderCountsPerRev = 2400;
constexpr int wheelRangeDegrees = 900;
constexpr int wheelMaxCounts = (encoderCountsPerRev * wheelRangeDegrees) / 360;
constexpr int wheelHalfCounts = wheelMaxCounts / 2;
constexpr bool invertWheel = false;

constexpr int pedalFilterSamples = 5;

constexpr PedalConfig acceleratorPedal{9, 44, 20, 1200, false, 0.20f};
constexpr PedalConfig brakePedal{10, 2649, 45, 3800, false, 0.20f};

constexpr uint32_t serialBaud = 115200;
constexpr size_t serialLineMax = 24;
constexpr uint32_t serialRxPollMs = 10;

constexpr uint32_t acquisitionPeriodMs = 2;
constexpr uint32_t telemetryPeriodMs = 500;

constexpr uint32_t acquisitionStack = 4096;
constexpr uint32_t hidStack = 4096;
constexpr uint32_t serialTxStack = 4096;
constexpr uint32_t serialRxStack = 3072;

constexpr uint8_t acquisitionPriority = 3;
constexpr uint8_t hidPriority = 3;
constexpr uint8_t serialPriority = 1;

constexpr uint8_t commandQueueLength = 8;
}
