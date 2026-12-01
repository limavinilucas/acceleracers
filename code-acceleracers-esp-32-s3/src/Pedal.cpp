#include "Pedal.h"

Pedal::Pedal(uint8_t pino, uint16_t minimo, uint16_t maximo)
    : pino(pino), minimo(minimo), maximo(maximo), filtrado(0.0f)
{
}

void Pedal::configurarAdc()
{
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
}

void Pedal::iniciar()
{
  pinMode(pino, INPUT);
  filtrado = lerMedia();
}

uint16_t Pedal::lerMedia() const
{
  uint32_t soma = 0;
  for (uint8_t i = 0; i < Config::AMOSTRAS_ADC; i++)
  {
    soma += analogRead(pino);
  }
  return soma / Config::AMOSTRAS_ADC;
}

uint8_t Pedal::atualizar()
{
  filtrado += Config::ALFA_PEDAL * (lerMedia() - filtrado);
  long valor = constrain((long)filtrado, (long)minimo, (long)maximo);
  return (uint8_t)map(valor, (long)minimo, (long)maximo, 0, 100);
}
