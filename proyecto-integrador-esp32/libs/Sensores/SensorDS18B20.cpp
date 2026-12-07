#include "SensorDS18B20.h"
#include <cstring>

SensorDS18B20::SensorDS18B20(DallasTemperature* dt, const uint8_t* addr)
    : busComun(dt), ultimaTemperatura(0.0f) {
    memcpy(direccion, addr, sizeof(DeviceAddress));
}

bool SensorDS18B20::begin() {
    return busComun->isConnected(direccion);
}

float SensorDS18B20::leer() {
    ultimaTemperatura = busComun->getTempC(direccion);
    return ultimaTemperatura;
}

float SensorDS18B20::getUltimaTemperatura() const {
    return ultimaTemperatura;
}
