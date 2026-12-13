# Proyecto Integrador ESP32

## Sistema de Monitoreo de Cadena de Frío para Productos Farmacéuticos y Perecederos

Sistema embebido basado en ESP32 capaz de monitorear temperatura interna y externa mediante sensores DS18B20, generar alarmas visuales y sonoras, registrar información en una memoria MicroSD y proporcionar supervisión remota mediante una interfaz gráfica HMI desarrollada en Python.

---

# Integrantes

| Nombre Completo | Matrícula UV | GitHub |
|----------------|-------------|---------|
| Andre Vega Morales | S22013537 | @AndreVg4 |
| Ricardo Abraham Sosa Calvario | S22013518 | @RicardoS22 |
| Isaac Vazquez Carrizo | S22013542 | @IsaacVzC |
| Eduardo Ramos Mateos | S22013532 | @Eduardo-Ramoss |

---

# Características

- Monitoreo de temperatura interna.
- Monitoreo de temperatura externa.
- Alarmas visuales.
- Alarmas sonoras.
- Registro en MicroSD.
- Dashboard HMI.
- Comunicación serial bidireccional.
- Arquitectura basada en Programación Orientada a Objetos.

---

# Arquitectura del Software

El proyecto se encuentra organizado en tres capas principales:

```text
Sensores
    ↓
SistemaControl
    ↓
Actuadores
```

### Sensores

Responsables de la adquisición de datos.

- SensorBase
- SensorDS18B20

### SistemaControl

Responsable de coordinar todo el sistema.

- SistemaControl
- RegistroTemperatura
- RegistroSD

### Actuadores

Responsables de la respuesta física del sistema.

- GestorAlarmas

### Dashboard HMI

Aplicación desarrollada en Python para supervisión y control remoto.

---

# UML Final

![Dashboard](diagrams/UML_Clases_Final.png)

---

# Diagrama de Conexiones

![Diagrama](../diagrams/img/Diagrama_Final.png)


---

# Requisitos

## Hardware

- ESP32 DevKit V1
- 2 Sensores DS18B20
- Resistencia Pull-Up 4.7 kΩ
- LED Verde
- LED Rojo
- Buzzer
- Módulo MicroSD

## Software

- Visual Studio Code
- PlatformIO
- Python 3.10+

---

# Instalación

## Clonar repositorio

```bash
git clone [URL_DEL_REPOSITORIO]
```

---

## Compilar firmware

```bash
pio run
```

---

## Cargar firmware

```bash
pio run -t upload
```

---

## Monitor serial

```bash
pio device monitor
```

---

# Dashboard HMI

Instalar dependencias:

```bash
pip install pyserial
```

Ejecutar:

```bash
python dashboard/dashboard_HMI.py
```

---

# Manual de Usuario

## Conexión

1. Conectar ESP32 por USB.
2. Ejecutar Dashboard.
3. Seleccionar puerto COM.
4. Presionar **Conectar**.

---

## Lecturas

La pantalla mostrará:

- Temperatura Interna.
- Temperatura Externa.
- Estado del sistema.
- Bitácora de eventos.

---

## Control Remoto

### Activar alarma

Botón:

```text
Forzar Alarma (ON)
```

Envía:

```text
ALARMA_ON
```

---

### Desactivar alarma

Botón:

```text
Normalizar Alarma (OFF)
```

Envía:

```text
ALARMA_OFF
```

---

### PWM

Permite enviar un valor entre:

```text
0 y 255
```

para el control de actuadores futuros.

---

# Pruebas Unitarias

Ejecutar:

```bash
pio test
```

Resultado esperado:

```text
3 test cases: 3 succeeded
```

---

# Estructura del Repositorio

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

# Evidencias

## Dashboard

![Dashboard](diagrams/HMI_Etapa3.png)

## Monitor Serial

diagrams/Monitor_serial_Etapa3.png

## Circuito
![Circuito](diagrams/Circuito_final.jpeg)

---

# Documentación Adicional

Disponible en:

```text
docs/

Manual_Usuario.md
Arquitectura_Software.md
Guia_Instalacion.md
Reporte_Final_Consolidado.pdf
```
