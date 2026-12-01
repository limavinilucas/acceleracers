#include "Volante.h"
#include <Arduino.h>
#include <math.h>
#include "Config.h"

namespace
{
DRAM_ATTR const int8_t TABELA[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};

portMUX_TYPE trava = portMUX_INITIALIZER_UNLOCKED;
volatile int32_t posicao = 0;
volatile uint8_t estadoAnterior = 0;
float filtrado = 0.0f;

uint8_t IRAM_ATTR lerEstado()
{
  return (digitalRead(Config::PIN_ENCODER_A) << 1) | digitalRead(Config::PIN_ENCODER_B);
}

void IRAM_ATTR tratarEncoder()
{
  uint8_t estado = lerEstado();
  portENTER_CRITICAL_ISR(&trava);
  int32_t nova = posicao + Config::SENTIDO_ENCODER * TABELA[(estadoAnterior << 2) | estado];
  posicao = constrain(nova, -Config::LIMITE_VOLANTE, Config::LIMITE_VOLANTE);
  estadoAnterior = estado;
  portEXIT_CRITICAL_ISR(&trava);
}
}

namespace Volante
{
void iniciar()
{
  pinMode(Config::PIN_ENCODER_A, INPUT_PULLUP);
  pinMode(Config::PIN_ENCODER_B, INPUT_PULLUP);
  estadoAnterior = lerEstado();
  attachInterrupt(digitalPinToInterrupt(Config::PIN_ENCODER_A), tratarEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(Config::PIN_ENCODER_B), tratarEncoder, CHANGE);
}

int16_t atualizar()
{
  portENTER_CRITICAL(&trava);
  int32_t atual = posicao;
  portEXIT_CRITICAL(&trava);
  filtrado += Config::ALFA_VOLANTE * (atual - filtrado);
  return (int16_t)lroundf(filtrado);
}

void centralizar()
{
  portENTER_CRITICAL(&trava);
  posicao = 0;
  portEXIT_CRITICAL(&trava);
}
}
