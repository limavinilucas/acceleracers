#pragma once
#include <stddef.h>
#include <stdint.h>
#include "Tipos.h"

namespace Protocolo
{
constexpr uint8_t INICIO_TX = 0xAA;
constexpr uint8_t INICIO_RX = 0x55;
constexpr size_t TAMANHO_QUADRO_TX = 10;
constexpr size_t TAMANHO_QUADRO_RX = 4;

size_t montarQuadroTelemetria(const Amostra &amostra, uint32_t tempoMs, uint8_t *saida);

class Receptor
{
public:
  bool alimentar(uint8_t byteRecebido, Comando &comando);

private:
  uint8_t buffer[TAMANHO_QUADRO_RX] = {0};
  size_t indice = 0;
};
}
