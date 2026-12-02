#include <Arduino.h>
#include <USB.h>
#include "config.h"
#include "tasks.h"

void setup()
{
  Serial.begin(cfg::serialBaud);

  USB.VID(cfg::usbVid);
  USB.PID(cfg::usbPid);
  USB.productName(cfg::usbProductName);
  USB.manufacturerName(cfg::usbManufacturerName);
  USB.usbVersion(0x0200);
  USB.begin();

  if (!tasks::start())
  {
    for (;;)
    {
      delay(1000);
    }
  }
}

void loop()
{
  vTaskDelete(nullptr);
}
