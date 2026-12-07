#ifndef REGISTRO_TEMPERATURA_H
#define REGISTRO_TEMPERATURA_H

class RegistroTemperatura {
protected:
    float limiteInferior;
    float limiteSuperior;

public:
    RegistroTemperatura(float min, float max)
        : limiteInferior(min), limiteSuperior(max) {}
    virtual ~RegistroTemperatura() {}
    virtual bool begin() = 0;
    virtual bool guardar(const char* registro) = 0;
};

#endif
