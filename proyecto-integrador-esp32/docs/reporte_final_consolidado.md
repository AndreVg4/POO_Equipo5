# Universidad Veracruzana

## Facultad de Instrumentación Electrónica

# Proyecto Integrador ESP32

## Sistema de Monitoreo de Cadena de Frío para Productos Farmacéuticos y Perecederos

### Experiencia Educativa

Temas Selectos de Instrumentación Electrónica II (IEDI 18005)

# Reporte Final Consolidado

---

## Integrantes

| Nombre Completo del Integrante | Matrícula UV | Usuario de GitHub |
| :--- | :--- | :--- |
| Andre Vega Morales | S22013537 | @AndreVg4 |
| Ricardo Abraham Sosa Calvario | S22013518 | @RicardoS22 |
| Isaac Vazquez Carrizo | S22013542 | @IsaacVzC |
| Eduardo Ramos Mateos | S22013532 | @Eduardo-Ramoss |

### Repositorio GitHub 
https://github.com/AndreVg4/POO_Equipo5


### Fecha

```text
15/12/2026
```

---

# 1. Introducción

La cadena de frío es un conjunto de procesos destinados a mantener productos sensibles a la temperatura dentro de un rango térmico específico durante su almacenamiento y transporte. En aplicaciones farmacéuticas y alimenticias, una desviación térmica puede comprometer la calidad, seguridad y efectividad de los productos.

Con el objetivo de supervisar dichas condiciones, se desarrolló un sistema embebido basado en ESP32 capaz de monitorear temperaturas internas y externas mediante sensores digitales DS18B20, generar alarmas visuales y acústicas, almacenar registros históricos en una memoria MicroSD y proporcionar supervisión remota a través de un Dashboard HMI desarrollado en Python.

---

# 2. Objetivo General

Diseñar e implementar un sistema inteligente de monitoreo de cadena de frío basado en ESP32 utilizando Programación Orientada a Objetos y una interfaz HMI para supervisión y control remoto de variables térmicas.

---

# 3. Objetivos Específicos

- Monitorear la temperatura interna de un contenedor refrigerado.
- Monitorear la temperatura ambiente externa.
- Detectar condiciones térmicas fuera de rango.
- Activar alarmas visuales y sonoras.
- Registrar mediciones en una tarjeta MicroSD.
- Aplicar encapsulamiento, herencia y polimorfismo.
- Implementar una interfaz gráfica HMI utilizando Python.
- Habilitar comunicación bidireccional entre ESP32 y Dashboard.

---

# 4. Descripción General del Sistema

El sistema está dividido en tres capas principales:

```text
Sensores
    ↓
SistemaControl
    ↓
Actuadores
```

Además, una aplicación HMI desarrollada en Python permite la supervisión remota y el envío de comandos al sistema mediante comunicación serial UART.

---

# 5. Hardware Utilizado

## Unidad de Procesamiento

- ESP32 DevKit V1

## Sensores

- DS18B20 Interno
- DS18B20 Externo

## Actuadores

- LED Verde
- LED Rojo
- Buzzer Piezoeléctrico

## Almacenamiento

- Módulo MicroSD SPI

## Comunicación

- UART USB

---

# 6. Variables Monitoreadas

| Variable | Unidad |
|-----------|---------|
| Temperatura Interna | °C |
| Temperatura Externa | °C |
| Estado de Alarma | Booleano |
| Estado del Sistema | Texto |
| PWM de Actuador | % |

---

# 7. Arquitectura de Software

El sistema utiliza una arquitectura modular basada en Programación Orientada a Objetos.

## Capa Sensores

Responsable de la adquisición de información física.

Clases:

- SensorBase
- SensorDS18B20

---

## Capa Actuadores

Responsable de la señalización y control.

Clases:

- GestorAlarmas

Funciones:

- Activación de LEDs.
- Activación de buzzer.
- Gestión de PWM.
- Control manual y automático.

---

## Capa SistemaControl

Responsable de coordinar todos los módulos.

Clases:

- SistemaControl
- RegistroTemperatura
- RegistroSD

Funciones:

- Lectura de sensores.
- Registro de datos.
- Recepción de comandos.
- Supervisión térmica.
- Gestión de alarmas.

---

## Dashboard HMI

Aplicación desarrollada en Python mediante:

- Tkinter
- PySerial
- Threading

Funciones:

- Monitoreo en tiempo real.
- Bitácora de eventos.
- Control remoto.
- Comunicación serial bidireccional.

---

# 8. Programación Orientada a Objetos

## Encapsulamiento

Los atributos internos de cada módulo se declararon como privados para proteger la información del sistema.

Ejemplo:

```cpp
private:

DeviceAddress direccion;

float ultimaTemperatura;
```

---

## Herencia

Se implementó una clase abstracta denominada:

```cpp
SensorBase
```

De ella hereda:

```cpp
SensorDS18B20
```

permitiendo reutilizar la interfaz para futuros sensores.

---

## Polimorfismo

La clase abstracta:

```cpp
RegistroTemperatura
```

define:

```cpp
virtual bool guardar(...) = 0;
```

Posteriormente:

```cpp
RegistroSD
```

implementa el comportamiento específico para almacenamiento físico.

---

## Despacho Polimórfico

El sistema utiliza punteros a clases base:

```cpp
SensorBase* sensorInterno;

SensorBase* sensorExterno;

RegistroTemperatura* registrador;
```

permitiendo desacoplar la lógica del sistema de las implementaciones particulares.

---

# 9. UML Final

![UML](/diagrams/UML_Clases_Final.png)


---

# 10. Diagrama de Conexiones

![Diagrama](/diagrams/Diagrama_Final.png)

---

# 11. Pruebas Unitarias

Se implementaron pruebas utilizando Unity dentro de PlatformIO.

## Casos de Prueba

### test_alarma_activada

Verifica que el sistema detecte correctamente una condición de alarma.

---

### test_alarma_desactivada

Valida el estado normal cuando la temperatura se encuentra dentro del rango permitido.

---

### test_limites_temperatura

Verifica el rango operativo definido para la cadena de frío.

```text
2 °C ≤ Temperatura ≤ 8 °C
```

---

## Resultado

```text
3 test cases: 3 succeeded
```

Insertar evidencia:

```text
../diagrams/pruebas_unitarias.png
```

---

# 12. Dashboard HMI

La interfaz implementada permite:

- Visualizar temperaturas internas y externas.
- Conectarse al ESP32 mediante UART.
- Mostrar una bitácora de eventos.
- Activar alarmas manualmente.
- Enviar comandos PWM.
- Mostrar el estado del sistema en tiempo real.

![Dashboard](diagrams/HMI_Etapa3.png)

---

# 13. Comunicación Bidireccional

## Dashboard → ESP32

Comandos implementados:

```text
ALARMA_ON
```

```text
ALARMA_OFF
```

```text
PWM:valor
```

---

## ESP32 → Dashboard

Telemetría transmitida:

```text
Interna: xx.xx Externa: xx.xx
```

Mensajes de eventos:

```text
[CMD] Alarma activada desde HMI
```

```text
[PWM] valor
```

---

# 14. Evidencias de Funcionamiento

## Monitor Serial

![Monitor Serie](Monitor_Serie.png)


Ejemplo:

```text
Interna: 7.12 Externa: 23.56

[CMD] Alarma activada desde HMI

[PWM] 120
```

---

## Dashboard HMI

![Dashboard](HMI_Etapa3.png)

---

## Circuito Físico

![Circuito](diagrams/Circuito_final.jpeg)

# 15. Video Demostrativo

Enlace:
https://drive.google.com/file/d/1FFuMnK7G3jpcbCYEjmIcRjAyryCU4vRI/view?usp=sharing

---

# 16. Estructura Final del Proyecto

```text
Proyecto_integrador_POO/

docs/

diagrams/

dashboard/

include/

lib/
├── Sensores/
├── Actuadores/
└── SistemaControl/

src/

test/

platformio.ini

README.md
```

---

# 17. Conclusiones

Se desarrolló exitosamente un sistema integral de monitoreo de cadena de frío basado en ESP32, aplicando principios de Programación Orientada a Objetos y una arquitectura modular compuesta por sensores, control y actuadores.

La implementación de una interfaz HMI permitió supervisar las variables críticas en tiempo real, registrar eventos, gestionar alarmas y establecer comunicación bidireccional con el sistema embebido. La arquitectura desarrollada facilita futuras ampliaciones, como la integración de ventiladores o sistemas de refrigeración activa mediante control PWM.
