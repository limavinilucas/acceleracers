#include "Protocolo.h"

namespace
{
uint8_t calcularChecksum(const uint8_t *dados, size_t tamanho)
{
  uint8_t resultado = 0;
  for (size_t i = 0; i < tamanho; i++)
  {
    resultado ^= dados[i];
  }
  return resultado;
}

bool tipoConhecido(uint8_t tipo)
{
  return tipo == static_cast<uint8_t>(TipoComando::CentralizarVolante) ||
         tipo == static_cast<uint8_t>(TipoComando::Vibracao);
}
}

namespace Protocolo
{
size_t montarQuadroTelemetria(const Amostra &amostra, uint32_t tempoMs, uint8_t *saida)
{
  saida[0] = INICIO_TX;
  saida[1] = amostra.acelerador;
  saida[2] = amostra.freio;
  saida[3] = (uint8_t)(amostra.volante & 0xFF);
  saida[4] = (uint8_t)((amostra.volante >> 8) & 0xFF);
  saida[5] = (uint8_t)(tempoMs & 0xFF);
  saida[6] = (uint8_t)((tempoMs >> 8) & 0xFF);
  saida[7] = (uint8_t)((tempoMs >> 16) & 0xFF);
  saida[8] = (uint8_t)((tempoMs >> 24) & 0xFF);
  saida[9] = calcularChecksum(&saida[1], 8);
  return TAMANHO_QUADRO_TX;
}

bool Receptor::alimentar(uint8_t byteRecebido, Comando &comando)
{
  if (indice == 0 && byteRecebido != INICIO_RX)
  {
    return false;
  }
  buffer[indice++] = byteRecebido;
  if (indice < TAMANHO_QUADRO_RX)
  {
    return false;
  }
  indice = 0;
  if (buffer[3] != calcularChecksum(&buffer[1], 2) || !tipoConhecido(buffer[1]))
  {
    return false;
  }
  comando.tipo = static_cast<TipoComando>(buffer[1]);
  comando.valor = buffer[2];
  return true;
}
}
