#include "pedal.h"
#include <Arduino.h>

Pedal::Pedal(const PedalConfig &config)
    : config_(config), ema_(static_cast<float>(config.rest)), initialized_(false)
{
}

void Pedal::begin()
{
  analogReadResolution(12);
  analogSetPinAttenuation(config_.pin, ADC_11db);
}

uint16_t Pedal::readMedian() const
{
  uint16_t samples[cfg::pedalFilterSamples];

  for (int i = 0; i < cfg::pedalFilterSamples; i++)
  {
    samples[i] = static_cast<uint16_t>(analogRead(config_.pin));
  }

  for (int i = 1; i < cfg::pedalFilterSamples; i++)
  {
    const uint16_t key = samples[i];
    int j = i - 1;

    while (j >= 0 && samples[j] > key)
    {
      samples[j + 1] = samples[j];
      j--;
    }

    samples[j + 1] = key;
  }

  return samples[cfg::pedalFilterSamples / 2];
}

uint8_t Pedal::toHid(int filtered) const
{
  const int threshold = config_.rest + config_.deadzone;
  const int span = config_.maximum - threshold;
  const int clamped = constrain(filtered, config_.rest, config_.maximum);

  if (clamped <= threshold || span <= 0)
  {
    return 0;
  }

  int output = map(clamped - threshold, 0, span, 0, 255);

  if (config_.invert)
  {
    output = 255 - output;
  }

  return static_cast<uint8_t>(constrain(output, 0, 255));
}

PedalSample Pedal::read()
{
  const uint16_t median = readMedian();

  if (!initialized_)
  {
    ema_ = static_cast<float>(median);
    initialized_ = true;
  }

  ema_ = config_.emaAlpha * median + (1.0f - config_.emaAlpha) * ema_;

  const int filtered = static_cast<int>(ema_ + 0.5f);

  return PedalSample{median, static_cast<uint16_t>(filtered), toHid(filtered)};
}
