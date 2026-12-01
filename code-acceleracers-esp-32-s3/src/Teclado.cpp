#include "Teclado.h"
#include <Arduino.h>
#include <USBHIDKeyboard.h>
#include <math.h>
#include "Config.h"

namespace
{
struct Tecla
{
  char caractere;
  bool pressionada;
};

USBHIDKeyboard teclado;
Tecla teclaAcelerador = {Config::TECLA_ACELERADOR, false};
Tecla teclaFreio = {Config::TECLA_FREIO, false};
Tecla teclaEsquerda = {Config::TECLA_ESQUERDA, false};
Tecla teclaDireita = {Config::TECLA_DIREITA, false};
uint32_t ultimoEnvioUs = 0;

uint32_t ajustarTempo(uint32_t tempo)
{
  if (tempo > 0 && tempo < Config::TEMPO_MINIMO_MS)
  {
    return Config::TEMPO_MINIMO_MS;
  }
  if (tempo > Config::PERIODO_PWM_MS - Config::TEMPO_MINIMO_MS)
  {
    return Config::PERIODO_PWM_MS;
  }
  return tempo;
}

bool naJanela(uint32_t tempoAtivo)
{
  return (millis() % Config::PERIODO_PWM_MS) < tempoAtivo;
}

void definirTecla(Tecla &tecla, bool deveApertar)
{
  if (deveApertar == tecla.pressionada)
  {
    return;
  }
  if (micros() - ultimoEnvioUs < Config::INTERVALO_MINIMO_HID_US)
  {
    return;
  }
  if (deveApertar)
  {
    teclado.press(tecla.caractere);
  }
  else
  {
    teclado.release(tecla.caractere);
  }
  tecla.pressionada = deveApertar;
  ultimoEnvioUs = micros();
}

uint32_t tempoDoPedal(uint8_t percentual)
{
  if (percentual < Config::ZONA_MORTA_PEDAL)
  {
    return 0;
  }
  return ajustarTempo(percentual * Config::PERIODO_PWM_MS / 100);
}

void calcularVolante(int16_t posicao, int8_t &lado, uint32_t &tempo)
{
  float deslocamento = fabsf((float)posicao);
  if (deslocamento <= Config::ZONA_MORTA_VOLANTE)
  {
    lado = 0;
    tempo = 0;
    return;
  }
  lado = posicao > 0 ? 1 : -1;
  float proporcao = (deslocamento - Config::ZONA_MORTA_VOLANTE) /
                    (float)(Config::LIMITE_VOLANTE - Config::ZONA_MORTA_VOLANTE);
  tempo = ajustarTempo((uint32_t)(constrain(proporcao, 0.0f, 1.0f) * Config::PERIODO_PWM_MS));
}
}

namespace Teclado
{
void iniciar()
{
  teclado.begin();
}

void atualizar(const Amostra &amostra)
{
  int8_t ladoVolante;
  uint32_t tempoVolante;
  calcularVolante(amostra.volante, ladoVolante, tempoVolante);
  bool janelaVolante = naJanela(tempoVolante);

  definirTecla(teclaAcelerador, naJanela(tempoDoPedal(amostra.acelerador)));
  definirTecla(teclaFreio, naJanela(tempoDoPedal(amostra.freio)));
  definirTecla(teclaEsquerda, janelaVolante && ladoVolante < 0);
  definirTecla(teclaDireita, janelaVolante && ladoVolante > 0);
}
}
