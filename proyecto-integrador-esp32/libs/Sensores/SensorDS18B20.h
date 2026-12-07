#ifndef SENSOR_DS18B20_H
#define SENSOR_DS18B20_H

#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "SensorBase.h"

class SensorDS18B20 : public SensorBase {
private:
    DallasTemperature* busComun;
    DeviceAddress direccion;
    float ultimaTemperatura;

public:
    SensorDS18B20(DallasTemperature* dt, const uint8_t* addr);
    bool begin() override;
    float leer() override;
    float getUltimaTemperatura() const;
};

#endif
