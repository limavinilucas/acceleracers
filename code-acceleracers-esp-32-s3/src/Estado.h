#pragma once
#include <stdint.h>
#include "Tipos.h"

namespace Estado
{
void iniciar();
void publicarPedais(uint8_t acelerador, uint8_t freio);
void publicarVolante(int16_t volante);
Amostra copiar();
}
