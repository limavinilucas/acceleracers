#include <Arduino.h>
#include <USB.h>
#include <USBHIDKeyboard.h>

constexpr uint8_t PIN_ACELERADOR = 9;
constexpr uint8_t PIN_FREIO = 10;
constexpr uint8_t PIN_ENCODER_A = 15;
constexpr uint8_t PIN_ENCODER_B = 16;
constexpr char TECLA_ACELERADOR = 'w';
constexpr char TECLA_FREIO = 's';
constexpr char TECLA_ESQUERDA = 'a';
constexpr char TECLA_DIREITA = 'd';

constexpr uint32_t PERIODO_PWM_MS = 100;
constexpr uint32_t TEMPO_MINIMO_MS = 10;
constexpr uint32_t INTERVALO_ENVIO_US = 2000;

constexpr uint8_t AMOSTRAS = 8;
constexpr float ALFA_PEDAL = 0.2f;
constexpr uint8_t ZONA_MORTA_PEDAL = 3;
constexpr uint32_t INTERVALO_PEDAL_MS = 20;

constexpr int8_t SENTIDO = 1;
constexpr int32_t LIMITE = 1200;
constexpr int32_t ZONA_MORTA_VOLANTE = 20;
constexpr float ALFA_VOLANTE = 0.3f;
constexpr uint32_t INTERVALO_VOLANTE_MS = 10;

const int8_t TABELA[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};

struct Pedal
{
  uint8_t pino;
  char tecla;
  uint16_t minimo;
  uint16_t maximo;
  float filtrado;
  uint32_t tempoAtivo;
  bool pressionada;
};

Pedal acelerador = {PIN_ACELERADOR, TECLA_ACELERADOR, 0, 4095, 0.0f, 0, false};
Pedal freio = {PIN_FREIO, TECLA_FREIO, 0, 4095, 0.0f, 0, false};

USBHIDKeyboard teclado;

volatile int32_t posicao = 0;
volatile uint8_t estadoAnterior = 0;

float filtradoVolante = 0.0f;
int8_t ladoVolante = 0;
uint32_t tempoVolante = 0;
bool esquerdaPressionada = false;
bool direitaPressionada = false;

uint32_t ultimaLeituraPedal = 0;
uint32_t ultimaLeituraVolante = 0;
uint32_t ultimoEnvio = 0;

void IRAM_ATTR tratarEncoder()
{
  uint8_t estado = (digitalRead(PIN_ENCODER_A) << 1) | digitalRead(PIN_ENCODER_B);
  int32_t novaPosicao = posicao + SENTIDO * TABELA[(estadoAnterior << 2) | estado];
  posicao = constrain(novaPosicao, -LIMITE, LIMITE);
  estadoAnterior = estado;
}

uint32_t ajustarTempo(uint32_t tempo)
{
  if (tempo > 0 && tempo < TEMPO_MINIMO_MS)
  {
    return TEMPO_MINIMO_MS;
  }
  if (tempo > PERIODO_PWM_MS - TEMPO_MINIMO_MS)
  {
    return PERIODO_PWM_MS;
  }
  return tempo;
}

bool naJanela(uint32_t tempoAtivo)
{
  return (millis() % PERIODO_PWM_MS) < tempoAtivo;
}

void definirTecla(char tecla, bool &estado, bool deveApertar)
{
  if (deveApertar == estado)
  {
    return;
  }
  if (micros() - ultimoEnvio < INTERVALO_ENVIO_US)
  {
    return;
  }
  if (deveApertar)
  {
    teclado.press(tecla);
  }
  else
  {
    teclado.release(tecla);
  }
  estado = deveApertar;
  ultimoEnvio = micros();
}

uint16_t lerMedia(uint8_t pino)
{
  uint32_t soma = 0;
  for (uint8_t i = 0; i < AMOSTRAS; i++)
  {
    soma += analogRead(pino);
  }
  return soma / AMOSTRAS;
}

void calcularPedal(Pedal &pedal)
{
  pedal.filtrado += ALFA_PEDAL * (lerMedia(pedal.pino) - pedal.filtrado);
  long valor = constrain((long)pedal.filtrado, pedal.minimo, pedal.maximo);
  uint8_t percentual = map(valor, pedal.minimo, pedal.maximo, 0, 100);
  pedal.tempoAtivo = percentual < ZONA_MORTA_PEDAL ? 0 : ajustarTempo(percentual * PERIODO_PWM_MS / 100);
}

void calcularVolante()
{
  filtradoVolante += ALFA_VOLANTE * (posicao - filtradoVolante);
  float deslocamento = fabsf(filtradoVolante);

  if (deslocamento <= ZONA_MORTA_VOLANTE)
  {
    ladoVolante = 0;
    tempoVolante = 0;
    return;
  }

  ladoVolante = filtradoVolante > 0 ? 1 : -1;
  float proporcao = (deslocamento - ZONA_MORTA_VOLANTE) / (LIMITE - ZONA_MORTA_VOLANTE);
  tempoVolante = ajustarTempo((uint32_t)(constrain(proporcao, 0.0f, 1.0f) * PERIODO_PWM_MS));
}

void atualizarPedal(Pedal &pedal)
{
  definirTecla(pedal.tecla, pedal.pressionada, naJanela(pedal.tempoAtivo));
}

void atualizarVolante()
{
  bool janela = naJanela(tempoVolante);
  definirTecla(TECLA_ESQUERDA, esquerdaPressionada, janela && ladoVolante < 0);
  definirTecla(TECLA_DIREITA, direitaPressionada, janela && ladoVolante > 0);
}

void setup()
{
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  pinMode(acelerador.pino, INPUT);
  pinMode(freio.pino, INPUT);
  acelerador.filtrado = lerMedia(acelerador.pino);
  freio.filtrado = lerMedia(freio.pino);

  pinMode(PIN_ENCODER_A, INPUT_PULLUP);
  pinMode(PIN_ENCODER_B, INPUT_PULLUP);
  estadoAnterior = (digitalRead(PIN_ENCODER_A) << 1) | digitalRead(PIN_ENCODER_B);
  attachInterrupt(digitalPinToInterrupt(PIN_ENCODER_A), tratarEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_ENCODER_B), tratarEncoder, CHANGE);

  teclado.begin();
  USB.begin();
}

void loop()
{
  uint32_t agora = millis();

  if (agora - ultimaLeituraPedal >= INTERVALO_PEDAL_MS)
  {
    ultimaLeituraPedal = agora;
    calcularPedal(acelerador);
    calcularPedal(freio);
  }

  if (agora - ultimaLeituraVolante >= INTERVALO_VOLANTE_MS)
  {
    ultimaLeituraVolante = agora;
    calcularVolante();
  }

  atualizarPedal(acelerador);
  atualizarPedal(freio);
  atualizarVolante();
}