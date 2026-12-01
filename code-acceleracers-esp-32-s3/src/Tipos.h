#pragma once
#include <stdint.h>

struct Amostra
{
  uint8_t acelerador;
  uint8_t freio;
  int16_t volante;
};

enum class TipoComando : uint8_t
{
  CentralizarVolante = 0x01,
  Vibracao = 0x02
};

struct Comando
{
  TipoComando tipo;
  uint8_t valor;
};
