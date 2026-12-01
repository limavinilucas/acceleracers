#pragma once
#include <stdint.h>

namespace Config
{
constexpr uint8_t PIN_ACELERADOR = 9;
constexpr uint8_t PIN_FREIO = 10;
constexpr uint8_t PIN_ENCODER_A = 15;
constexpr uint8_t PIN_ENCODER_B = 16;
constexpr uint8_t PIN_VIBRACAO = 17;

constexpr char TECLA_ACELERADOR = 'w';
constexpr char TECLA_FREIO = 's';
constexpr char TECLA_ESQUERDA = 'a';
constexpr char TECLA_DIREITA = 'd';

constexpr uint32_t PERIODO_PWM_MS = 100;
constexpr uint32_t TEMPO_MINIMO_MS = 10;
constexpr uint32_t INTERVALO_MINIMO_HID_US = 2000;

constexpr uint8_t AMOSTRAS_ADC = 8;
constexpr uint16_t ADC_MINIMO = 0;
constexpr uint16_t ADC_MAXIMO = 4095;
constexpr float ALFA_PEDAL = 0.2f;
constexpr uint8_t ZONA_MORTA_PEDAL = 3;

constexpr int8_t SENTIDO_ENCODER = 1;
constexpr int32_t LIMITE_VOLANTE = 1200;
constexpr int32_t ZONA_MORTA_VOLANTE = 20;
constexpr float ALFA_VOLANTE = 0.3f;

constexpr uint32_t FREQUENCIA_VIBRACAO_HZ = 5000;
constexpr uint8_t RESOLUCAO_VIBRACAO_BITS = 8;
constexpr uint8_t CANAL_VIBRACAO = 0;

constexpr unsigned long BAUD_SERIAL = 115200;

constexpr uint32_t PERIODO_PEDAIS_MS = 20;
constexpr uint32_t PERIODO_VOLANTE_MS = 10;
constexpr uint32_t PERIODO_TECLADO_MS = 1;
constexpr uint32_t PERIODO_TELEMETRIA_MS = 20;
constexpr uint32_t PERIODO_RECEPCAO_MS = 5;

constexpr uint32_t PILHA_BYTES = 4096;
constexpr uint8_t TAMANHO_FILA_COMANDOS = 8;
}
