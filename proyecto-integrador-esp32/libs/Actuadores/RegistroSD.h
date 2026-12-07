#ifndef REGISTRO_SD_H
#define REGISTRO_SD_H

#include <SD.h>
#include <SPI.h>
#include "RegistroTemperatura.h"

class RegistroSD : public RegistroTemperatura {
private:
    uint8_t pinCS;
    bool inicializado;

public:
    RegistroSD(uint8_t cs, float min, float max);
    bool begin() override;
    bool guardar(const char* registro) override;
};

#endif
