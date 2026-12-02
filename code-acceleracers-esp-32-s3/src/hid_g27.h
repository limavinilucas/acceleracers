#pragma once

#include <USBHID.h>
#include "config.h"
#include "types.h"

union WheelReport
{
  uint8_t bytes[cfg::hidReportSize];

  struct
  {
    uint8_t buttons0;
    uint8_t buttons1;
    uint8_t buttons2;
    uint8_t wheelLsbButtons;
    uint8_t wheelMsb;
    uint8_t accelerator;
    uint8_t brake;
    uint8_t clutch;
    uint8_t vendor[3];
  } fields;
};

class G27Device : public USBHIDDevice
{
public:
  G27Device();
  void begin();
  void publish(const AxesSnapshot &snapshot);
  void send();

  uint16_t _onGetDescriptor(uint8_t *buffer) override;
  uint16_t _onGetFeature(uint8_t reportId, uint8_t *buffer, uint16_t len) override;
  void _onSetFeature(uint8_t reportId, const uint8_t *buffer, uint16_t len) override;
  void _onOutput(uint8_t reportId, const uint8_t *buffer, uint16_t len) override;

private:
  void setWheel(uint16_t value);
  void setPedals(uint8_t accelerator, uint8_t brake);

  USBHID hid_;
  WheelReport report_;
};
