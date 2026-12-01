#include <Arduino.h>
#include <USB.h>
#include "Atuador.h"
#include "Config.h"
#include "Estado.h"
#include "Pedal.h"
#include "Tarefas.h"
#include "Teclado.h"
#include "Volante.h"

void setup()
{
  Serial.begin(Config::BAUD_SERIAL);
  Pedal::configurarAdc();
  Estado::iniciar();
  Volante::iniciar();
  Atuador::iniciar();
  Teclado::iniciar();
  USB.begin();
  if (!iniciarTarefas())
  {
    while (true)
    {
      delay(1000);
    }
  }
}

void loop()
{
  vTaskDelete(nullptr);
}
