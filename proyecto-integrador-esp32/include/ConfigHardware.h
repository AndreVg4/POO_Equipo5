#ifndef CONFIG_HARDWARE_H
#define CONFIG_HARDWARE_H

#include <Arduino.h>

// Buses y Sensores
#define PIN_ONEWIRE          4

// Actuadores Digitales (Alarmas)
#define PIN_LED_VERDE        26
#define PIN_LED_ROJO         27
#define PIN_BUZZER           25

// Actuador PWM (Peltier / Ventilación)
#define PIN_PWM_ACTUADOR     16 
#define PWM_CANAL            0
#define PWM_FREQ             5000
#define PWM_RESOLUCION       8

// Almacenamiento SPI
#define PIN_SD_CS            5

// Umbrales de Cadena de Frío (°C)
#define TEMP_MINIMA          2.0f
#define TEMP_MAXIMA          8.0f

#endif
