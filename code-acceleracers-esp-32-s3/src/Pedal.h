#pragma once
#include <Arduino.h>
#include "Config.h"

class Pedal
{
public:
  Pedal(uint8_t pino, uint16_t minimo = Config::ADC_MINIMO, uint16_t maximo = Config::ADC_MAXIMO);
  static void configurarAdc();
  void iniciar();
  uint8_t atualizar();

private:
  uint16_t lerMedia() const;
  uint8_t pino;
  uint16_t minimo;
  uint16_t maximo;
  float filtrado;
};
