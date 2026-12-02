#include "tasks.h"
#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
#include "config.h"
#include "hid_g27.h"
#include "pedal.h"
#include "serial_link.h"
#include "types.h"
#include "wheel_encoder.h"

namespace
{
QueueHandle_t hidQueue = nullptr;
QueueHandle_t telemetryQueue = nullptr;
QueueHandle_t commandQueue = nullptr;

WheelEncoder wheelEncoder;
Pedal acceleratorPedal(cfg::acceleratorPedal);
Pedal brakePedal(cfg::brakePedal);
G27Device g27;

void acquisitionTask(void *)
{
  TickType_t lastWake = xTaskGetTickCount();
  uint32_t lastTelemetry = 0;
  bool telemetryEnabled = true;

  for (;;)
  {
    Command command;

    while (xQueueReceive(commandQueue, &command, 0) == pdTRUE)
    {
      switch (command)
      {
      case Command::ZeroWheel:
        wheelEncoder.zero();
        break;
      case Command::TelemetryOn:
        telemetryEnabled = true;
        break;
      case Command::TelemetryOff:
        telemetryEnabled = false;
        break;
      default:
        break;
      }
    }

    AxesSnapshot snapshot{};
    snapshot.timestampMs = millis();
    snapshot.wheel = wheelEncoder.read();
    snapshot.accelerator = acceleratorPedal.read();
    snapshot.brake = brakePedal.read();

    xQueueOverwrite(hidQueue, &snapshot);

    if (telemetryEnabled && snapshot.timestampMs - lastTelemetry >= cfg::telemetryPeriodMs)
    {
      lastTelemetry = snapshot.timestampMs;
      xQueueOverwrite(telemetryQueue, &snapshot);
    }

    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(cfg::acquisitionPeriodMs));
  }
}

void hidTask(void *)
{
  AxesSnapshot snapshot;

  for (;;)
  {
    if (xQueueReceive(hidQueue, &snapshot, portMAX_DELAY) == pdTRUE)
    {
      g27.publish(snapshot);
      g27.send();
    }
  }
}

void serialTxTask(void *)
{
  AxesSnapshot snapshot;
  char buffer[96];

  for (;;)
  {
    if (xQueueReceive(telemetryQueue, &snapshot, portMAX_DELAY) == pdTRUE)
    {
      const size_t length = serial_link::formatTelemetry(snapshot, buffer, sizeof(buffer));
      Serial.write(reinterpret_cast<const uint8_t *>(buffer), length);
    }
  }
}

void serialRxTask(void *)
{
  char line[cfg::serialLineMax];
  size_t length = 0;

  for (;;)
  {
    while (Serial.available() > 0)
    {
      const char c = static_cast<char>(Serial.read());

      if (c == '\n' || c == '\r')
      {
        if (length > 0)
        {
          line[length] = '\0';
          const Command command = serial_link::parseCommand(line);

          if (command != Command::None)
          {
            xQueueSend(commandQueue, &command, 0);
          }

          length = 0;
        }
      }
      else if (length < cfg::serialLineMax - 1)
      {
        line[length++] = c;
      }
    }

    vTaskDelay(pdMS_TO_TICKS(cfg::serialRxPollMs));
  }
}
}

namespace tasks
{
bool start()
{
  hidQueue = xQueueCreate(1, sizeof(AxesSnapshot));
  telemetryQueue = xQueueCreate(1, sizeof(AxesSnapshot));
  commandQueue = xQueueCreate(cfg::commandQueueLength, sizeof(Command));

  if (hidQueue == nullptr || telemetryQueue == nullptr || commandQueue == nullptr)
  {
    return false;
  }

  wheelEncoder.begin();
  acceleratorPedal.begin();
  brakePedal.begin();
  g27.begin();

  xTaskCreatePinnedToCore(acquisitionTask, "acquisition", cfg::acquisitionStack, nullptr, cfg::acquisitionPriority, nullptr, 1);
  xTaskCreatePinnedToCore(hidTask, "hid", cfg::hidStack, nullptr, cfg::hidPriority, nullptr, 1);
  xTaskCreatePinnedToCore(serialTxTask, "serial_tx", cfg::serialTxStack, nullptr, cfg::serialPriority, nullptr, 0);
  xTaskCreatePinnedToCore(serialRxTask, "serial_rx", cfg::serialRxStack, nullptr, cfg::serialPriority, nullptr, 0);

  return true;
}
}
