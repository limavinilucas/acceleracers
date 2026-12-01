#include "Estado.h"
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

namespace
{
SemaphoreHandle_t mutex = nullptr;
Amostra atual = {0, 0, 0};
}

namespace Estado
{
void iniciar()
{
  mutex = xSemaphoreCreateMutex();
}

void publicarPedais(uint8_t acelerador, uint8_t freio)
{
  xSemaphoreTake(mutex, portMAX_DELAY);
  atual.acelerador = acelerador;
  atual.freio = freio;
  xSemaphoreGive(mutex);
}

void publicarVolante(int16_t volante)
{
  xSemaphoreTake(mutex, portMAX_DELAY);
  atual.volante = volante;
  xSemaphoreGive(mutex);
}

Amostra copiar()
{
  xSemaphoreTake(mutex, portMAX_DELAY);
  Amostra copia = atual;
  xSemaphoreGive(mutex);
  return copia;
}
}
