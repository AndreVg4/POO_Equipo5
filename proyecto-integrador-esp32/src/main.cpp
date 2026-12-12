#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#include "ConfigHardware.h"
#include "SensorDS18B20.h"
#include "GestorAlarmas.h"
#include "RegistroSD.h"
#include "SistemaControl.h"

// Direcciones físicas 64-bit del bus OneWire
const DeviceAddress ADDR_INTERNO = {
    0x28, 0xFF, 0xE5, 0x33, 0x62, 0x14, 0x03, 0x5F
};

const DeviceAddress ADDR_EXTERNO = {
    0x28, 0xC0, 0xB7, 0xB1, 0x00, 0x00, 0x00, 0x81
};

// Capa de bus compartido OneWire
OneWire oneWireBus(PIN_ONEWIRE);
DallasTemperature dallasSensors(&oneWireBus);

// Instanciación de objetos derivados
SensorDS18B20 sensorInt(&dallasSensors, ADDR_INTERNO);
SensorDS18B20 sensorExt(&dallasSensors, ADDR_EXTERNO);
RegistroSD registroSD(PIN_SD_CS, TEMP_MINIMA, TEMP_MAXIMA);
GestorAlarmas alarmas(PIN_LED_VERDE, PIN_LED_ROJO, PIN_BUZZER, PIN_PWM_ACTUADOR, PWM_CANAL);

// Inyección de dependencias mediante punteros a las clases base
SistemaControl sistema(
    &sensorInt,
    &sensorExt,
    &registroSD,
    &alarmas,
    &dallasSensors,
    TEMP_MINIMA,
    TEMP_MAXIMA
);

void setup() {
    Serial.begin(115200);
    dallasSensors.begin();
    sistema.begin();
}

void loop() {
    // Bucle continuo para respuesta en tiempo real a comandos de la HMI
    sistema.procesarComandosSerial();

    // Muestreo temporal no bloqueante con millis()
    static unsigned long marcaTiempo = 0;
    const unsigned long INTERVALO_MS = 5000;

    if (millis() - marcaTiempo >= INTERVALO_MS) {
        marcaTiempo = millis();
        sistema.actualizar();
    }
}
