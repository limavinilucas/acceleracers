#include "Tarefas.h"
#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>
#include "Atuador.h"
#include "Config.h"
#include "Estado.h"
#include "Pedal.h"
#include "Protocolo.h"
#include "Teclado.h"
#include "Tipos.h"
#include "Volante.h"

namespace
{
QueueHandle_t filaComandos = nullptr;

void tarefaPedais(void *)
{
  Pedal acelerador(Config::PIN_ACELERADOR);
  Pedal freio(Config::PIN_FREIO);
  acelerador.iniciar();
  freio.iniciar();
  TickType_t ultimaAtivacao = xTaskGetTickCount();
  for (;;)
  {
    uint8_t valorAcelerador = acelerador.atualizar();
    uint8_t valorFreio = freio.atualizar();
    Estado::publicarPedais(valorAcelerador, valorFreio);
    vTaskDelayUntil(&ultimaAtivacao, pdMS_TO_TICKS(Config::PERIODO_PEDAIS_MS));
  }
}

void tarefaVolante(void *)
{
  TickType_t ultimaAtivacao = xTaskGetTickCount();
  for (;;)
  {
    Estado::publicarVolante(Volante::atualizar());
    vTaskDelayUntil(&ultimaAtivacao, pdMS_TO_TICKS(Config::PERIODO_VOLANTE_MS));
  }
}

void tarefaTeclado(void *)
{
  TickType_t ultimaAtivacao = xTaskGetTickCount();
  for (;;)
  {
    Teclado::atualizar(Estado::copiar());
    vTaskDelayUntil(&ultimaAtivacao, pdMS_TO_TICKS(Config::PERIODO_TECLADO_MS));
  }
}

void tarefaEnvioSerial(void *)
{
  uint8_t quadro[Protocolo::TAMANHO_QUADRO_TX];
  TickType_t ultimaAtivacao = xTaskGetTickCount();
  for (;;)
  {
    size_t tamanho = Protocolo::montarQuadroTelemetria(Estado::copiar(), millis(), quadro);
    if (Serial.availableForWrite() >= (int)tamanho)
    {
      Serial.write(quadro, tamanho);
    }
    vTaskDelayUntil(&ultimaAtivacao, pdMS_TO_TICKS(Config::PERIODO_TELEMETRIA_MS));
  }
}

void tarefaRecepcaoSerial(void *)
{
  Protocolo::Receptor receptor;
  Comando comando;
  for (;;)
  {
    while (Serial.available() > 0)
    {
      uint8_t recebido = (uint8_t)Serial.read();
      if (receptor.alimentar(recebido, comando))
      {
        xQueueSend(filaComandos, &comando, 0);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(Config::PERIODO_RECEPCAO_MS));
  }
}

void aplicarComando(const Comando &comando)
{
  switch (comando.tipo)
  {
  case TipoComando::CentralizarVolante:
    Volante::centralizar();
    break;
  case TipoComando::Vibracao:
    Atuador::definirVibracao(comando.valor);
    break;
  }
}

void tarefaAtuadores(void *)
{
  Comando comando;
  for (;;)
  {
    if (xQueueReceive(filaComandos, &comando, portMAX_DELAY) == pdTRUE)
    {
      aplicarComando(comando);
    }
  }
}

bool criarTarefa(TaskFunction_t funcao, const char *nome, UBaseType_t prioridade, BaseType_t nucleo)
{
  return xTaskCreatePinnedToCore(funcao, nome, Config::PILHA_BYTES, nullptr, prioridade, nullptr, nucleo) == pdPASS;
}
}

bool iniciarTarefas()
{
  filaComandos = xQueueCreate(Config::TAMANHO_FILA_COMANDOS, sizeof(Comando));
  if (filaComandos == nullptr)
  {
    return false;
  }
  bool sucesso = true;
  sucesso &= criarTarefa(tarefaTeclado, "Teclado", 3, 1);
  sucesso &= criarTarefa(tarefaVolante, "Volante", 2, 1);
  sucesso &= criarTarefa(tarefaPedais, "Pedais", 2, 1);
  sucesso &= criarTarefa(tarefaEnvioSerial, "EnvioSerial", 1, 0);
  sucesso &= criarTarefa(tarefaRecepcaoSerial, "RecepcaoSerial", 1, 0);
  sucesso &= criarTarefa(tarefaAtuadores, "Atuadores", 1, 0);
  return sucesso;
}
