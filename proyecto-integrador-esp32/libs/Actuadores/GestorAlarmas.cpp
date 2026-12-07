#include "GestorAlarmas.h"
#include "ConfigHardware.h"

GestorAlarmas::GestorAlarmas(uint8_t verde, uint8_t rojo, uint8_t buzzer, uint8_t pwmPin, uint8_t canal)
    : pinVerde(verde), pinRojo(rojo), pinBuzzer(buzzer), pinPwm(pwmPin),
      canalPwm(canal), estadoManual(FORZADO_AUTO) {}

void GestorAlarmas::begin() {
    pinMode(pinVerde, OUTPUT);
    pinMode(pinRojo, OUTPUT);
    pinMode(pinBuzzer, OUTPUT);

    ledcSetup(canalPwm, PWM_FREQ, PWM_RESOLUCION);
    ledcAttachPin(pinPwm, canalPwm);
    ledcWrite(canalPwm, 0);

    aplicarSalidas(false);
}

void GestorAlarmas::aplicarSalidas(bool activo) {
    if (activo) {
        digitalWrite(pinVerde, LOW);
        digitalWrite(pinRojo, HIGH);
        digitalWrite(pinBuzzer, HIGH);
    } else {
        digitalWrite(pinVerde, HIGH);
        digitalWrite(pinRojo, LOW);
        digitalWrite(pinBuzzer, LOW);
    }
}

void GestorAlarmas::actualizarEstadoTermico(bool fueraDeRango) {
    if (estadoManual == FORZADO_ACTIVO) {
        aplicarSalidas(true);
    } else if (estadoManual == FORZADO_INACTIVO) {
        aplicarSalidas(false);
    } else {
        aplicarSalidas(fueraDeRango);
    }
}

void GestorAlarmas::forzarAlarma() {
    estadoManual = FORZADO_ACTIVO;
    aplicarSalidas(true);
}

void GestorAlarmas::quitarAlarma() {
    estadoManual = FORZADO_INACTIVO;
    aplicarSalidas(false);
}

void GestorAlarmas::setPwm(uint8_t duty) {
    ledcWrite(canalPwm, duty);
}
