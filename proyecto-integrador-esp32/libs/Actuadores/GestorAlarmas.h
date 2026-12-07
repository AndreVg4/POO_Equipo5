#ifndef GESTOR_ALARMAS_H
#define GESTOR_ALARMAS_H

#include <Arduino.h>

enum EstadoForzado {
    FORZADO_AUTO,
    FORZADO_ACTIVO,
    FORZADO_INACTIVO
};

class GestorAlarmas {
private:
    uint8_t pinVerde;
    uint8_t pinRojo;
    uint8_t pinBuzzer;
    uint8_t pinPwm;
    uint8_t canalPwm;
    EstadoForzado estadoManual;

    void aplicarSalidas(bool activo);

public:
    GestorAlarmas(uint8_t verde, uint8_t rojo, uint8_t buzzer, uint8_t pwmPin, uint8_t canal);
    void begin();
    void actualizarEstadoTermico(bool fueraDeRango);
    void forzarAlarma();
    void quitarAlarma();
    void setPwm(uint8_t duty);
};

#endif
