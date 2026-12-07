#include "RegistroSD.h"

RegistroSD::RegistroSD(uint8_t cs, float min, float max)
    : RegistroTemperatura(min, max), pinCS(cs), inicializado(false) {}

bool RegistroSD::begin() {
    inicializado = SD.begin(pinCS);
    return inicializado;
}

bool RegistroSD::guardar(const char* registro) {
    if (!inicializado) return false;

    File archivo = SD.open("/temperaturas.csv", FILE_APPEND);
    if (!archivo) return false;

    archivo.println(registro);
    archivo.close();
    return true;
}
