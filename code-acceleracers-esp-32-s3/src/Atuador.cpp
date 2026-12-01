#include "Atuador.h"
#include <Arduino.h>
#include "Config.h"

namespace Atuador
{
void iniciar()
{
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(Config::PIN_VIBRACAO, Config::FREQUENCIA_VIBRACAO_HZ, Config::RESOLUCAO_VIBRACAO_BITS);
#else
  ledcSetup(Config::CANAL_VIBRACAO, Config::FREQUENCIA_VIBRACAO_HZ, Config::RESOLUCAO_VIBRACAO_BITS);
  ledcAttachPin(Config::PIN_VIBRACAO, Config::CANAL_VIBRACAO);
#endif
  definirVibracao(0);
}

void definirVibracao(uint8_t intensidade)
{
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(Config::PIN_VIBRACAO, intensidade);
#else
  ledcWrite(Config::CANAL_VIBRACAO, intensidade);
#endif
}
}
