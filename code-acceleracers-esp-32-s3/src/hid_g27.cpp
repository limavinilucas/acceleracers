#include "hid_g27.h"
#include <Arduino.h>
#include <string.h>
#include "hid_descriptor.h"

G27Device::G27Device() : report_{}
{
  hid_.addDevice(this, kG27ReportDescriptorSize);
  report_.fields.buttons0 = 0x08;
}

void G27Device::begin()
{
  hid_.begin();
}

void G27Device::setWheel(uint16_t value)
{
  value = constrain(value, 0, cfg::hidWheelMax);
  report_.fields.wheelLsbButtons = (value & 0x003F) << 2;
  report_.fields.wheelMsb = (value >> 6) & 0xFF;
}

void G27Device::setPedals(uint8_t accelerator, uint8_t brake)
{
  report_.fields.accelerator = accelerator;
  report_.fields.brake = brake;
  report_.fields.clutch = 0;
}

void G27Device::publish(const AxesSnapshot &snapshot)
{
  setWheel(snapshot.wheel.hidValue);
  setPedals(snapshot.accelerator.hidValue, snapshot.brake.hidValue);
}

void G27Device::send()
{
  if (!hid_.ready())
  {
    return;
  }

  hid_.SendReport(cfg::hidReportId, report_.bytes, sizeof(report_.bytes), 0);
}

uint16_t G27Device::_onGetDescriptor(uint8_t *buffer)
{
  memcpy(buffer, kG27ReportDescriptor, kG27ReportDescriptorSize);
  return kG27ReportDescriptorSize;
}

uint16_t G27Device::_onGetFeature(uint8_t, uint8_t *, uint16_t)
{
  return 0;
}

void G27Device::_onSetFeature(uint8_t, const uint8_t *, uint16_t)
{
}

void G27Device::_onOutput(uint8_t, const uint8_t *, uint16_t)
{
}
