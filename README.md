# Seguidor de Línea — Arduino UNO

Robot autónomo seguidor de línea con **Arduino UNO**, tres sensores infrarrojos **TCRT5000** y un puente H **L298N** para dos motores DC. Incluye firmware, guía de cableado paso a paso, diagrama visual y un sketch de diagnóstico de sensores.

## Hardware

| Componente | Cantidad |
| --- | --- |
| Arduino UNO | 1 |
| Sensores IR TCRT5000 (D0) | 3 |
| Puente H L298N | 1 |
| Motores DC con ruedas (2WD) | 2 |
| Batería recargable 9V | 1 |
| Protoboard y cables jumper | — |

## Conexiones principales

| Elemento | Pin Arduino |
| --- | --- |
| Sensor izquierdo (D0) | D2 |
| Sensor central (D0) | D3 |
| Sensor derecho (D0) | D4 |
| Motor izquierdo IN1 / IN2 | D8 / D9 |
| Motor derecho IN3 / IN4 | D10 / D11 |
| PWM ENA / ENB | D5 / D6 |

La guía completa con colores de cable y calibración de sensores está en [`GUIA_CONEXIONES.md`](GUIA_CONEXIONES.md).

## Archivos

| Archivo | Descripción |
| --- | --- |
| `seguidor_linea/seguidor_linea.ino` | Firmware principal: lectura de los 3 sensores y control diferencial de motores. |
| `diagnostico/diagnostico.ino` | Sketch de prueba para verificar cada sensor por separado. |
| `diagrama_visual.html` | Diagrama interactivo del cableado. |
| `GUIA_CONEXIONES.md` | Guía de montaje y calibración. |
| `tester.py` | Script auxiliar de pruebas. |

## Cómo cargar el firmware

1. Abre `seguidor_linea/seguidor_linea.ino` en Arduino IDE.
2. Selecciona la placa **Arduino UNO** y el puerto correcto.
3. Compila y sube el sketch.
4. Calibra los potenciómetros de cada sensor sobre fondo blanco y línea negra.

## Cómo funciona

Cada sensor entrega `HIGH`/`LOW` según detecte la línea. El firmware combina las tres lecturas para decidir la corrección:

- Centro sobre la línea → ambos motores avanzan.
- Desvío a un lado → se frena la rueda de ese lado y la otra corrige.
- Pérdida total de la línea → el robot gira buscando la línea.

## Tecnologías

Arduino (C++) · Electrónica · Robótica

## Autor

**Jhon Mavisoy** — [@Jhonmavisoy](https://github.com/Jhonmavisoy)
