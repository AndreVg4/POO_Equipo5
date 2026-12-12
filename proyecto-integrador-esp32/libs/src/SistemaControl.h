#ifndef SISTEMA_CONTROL_H
#define SISTEMA_CONTROL_H

#include <Arduino.h>
#include <DallasTemperature.h>
#include "SensorBase.h"
#include "RegistroTemperatura.h"
#include "GestorAlarmas.h"

class SistemaControl {
private:
    SensorBase* sensorInterno;
    SensorBase* sensorExterno;
    RegistroTemperatura* registrador;
    GestorAlarmas* gestorAlarmas;
    DallasTemperature* busOneWire;

    float tempMinima;
    float tempMaxima;

    void ejecutarComando(const char* cmd);

public:
    SistemaControl(SensorBase* sInt,
                   SensorBase* sExt,
                   RegistroTemperatura* reg,
                   GestorAlarmas* alarmas,
                   DallasTemperature* dallasBus,
                   float tMin,
                   float tMax);

    void begin();
    void actualizar();
    void procesarComandosSerial();
};

#endif
