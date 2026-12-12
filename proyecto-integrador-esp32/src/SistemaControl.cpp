#include "SistemaControl.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

SistemaControl::SistemaControl(SensorBase* sInt,
                               SensorBase* sExt,
                               RegistroTemperatura* reg,
                               GestorAlarmas* alarmas,
                               DallasTemperature* dallasBus,
                               float tMin,
                               float tMax)
    : sensorInterno(sInt), sensorExterno(sExt), registrador(reg),
      gestorAlarmas(alarmas), busOneWire(dallasBus),
      tempMinima(tMin), tempMaxima(tMax) {}

void SistemaControl::begin() {
    sensorInterno->begin();
    sensorExterno->begin();
    registrador->begin();
    gestorAlarmas->begin();
}

void SistemaControl::actualizar() {
    // Conversión síncrona en el bus compartido
    busOneWire->requestTemperatures();

    // Despacho polimórfico a través de punteros a la interfaz base
    float tInt = sensorInterno->leer();
    float tExt = sensorExterno->leer();

    // Escritura en SD evitando fragmentación del heap (sin Strings dinámicos)
    char bufferSD[48];
    snprintf(bufferSD, sizeof(bufferSD), "%.2f,%.2f", tInt, tExt);
    registrador->guardar(bufferSD);

    // Evaluación de estado térmico
    bool fueraDeRango = (tInt < tempMinima || tInt > tempMaxima);
    gestorAlarmas->actualizarEstadoTermico(fueraDeRango);

    // Trama de telemetría UART compatible con la regex del Dashboard Python
    char bufferUART[64];
    snprintf(bufferUART, sizeof(bufferUART), "Interna: %.2f Externa: %.2f", tInt, tExt);
    Serial.println(bufferUART);
}

void SistemaControl::procesarComandosSerial() {
    static char bufferRx[32];
    static uint8_t idx = 0;

    while (Serial.available() > 0) {
        char c = (char)Serial.read();
        if (c == '\n' || c == '\r') {
            if (idx > 0) {
                bufferRx[idx] = '\0';
                ejecutarComando(bufferRx);
                idx = 0;
            }
        } else if (idx < sizeof(bufferRx) - 1) {
            bufferRx[idx++] = c;
        }
    }
}

void SistemaControl::ejecutarComando(const char* cmd) {
    if (strcmp(cmd, "ALARMA_ON") == 0) {
        gestorAlarmas->forzarAlarma();
        Serial.println("[CMD] Alarma activada manualmente desde HMI");
    } 
    else if (strcmp(cmd, "ALARMA_OFF") == 0) {
        gestorAlarmas->quitarAlarma();
        Serial.println("[CMD] Alarma desactivada manualmente desde HMI");
    } 
    else if (strncmp(cmd, "PWM:", 4) == 0) {
        int duty = atoi(cmd + 4);
        duty = constrain(duty, 0, 255);
        gestorAlarmas->setPwm((uint8_t)duty);
        Serial.print("[CMD] PWM aplicado: ");
        Serial.println(duty);
    }
}
