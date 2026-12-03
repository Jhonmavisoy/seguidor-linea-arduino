# Guía Completa de Conexiones - Seguidor de Línea (Arduino UNO)

Esta guía te explica detalladamente cómo conectar cada uno de tus 3 sensores, el driver L298N, la batería recargable de 9V y el Arduino UNO, utilizando los cables que tienes en la foto.

---

## 1. Identificación de Componentes según tus Fotos

### Sensores (Foto 1)
* Tienes 3 módulos infrarrojos TCRT5000 / MH-Sensor-Series.
* Cada sensor tiene 4 pines: `VCC`, `GND`, `D0` (salida digital), `A0` (salida analógica).
* **Solamente usaremos `VCC`, `GND` y `D0`**. El pin `A0` queda sin conectar.
* En el sensor hay un potenciómetro azul pequeño con un tornillo: sirve para calibrar la sensibilidad entre el fondo blanco y la línea negra.

### Cables Jumper (Foto 1)
* Para conectar los sensores al Arduino/Protoboard necesitas cables **Hembra a Macho** (el extremo hembra entra en los pines de los sensores y el macho en la protoboard o Arduino).

---

## 2. Mapa Exacto de Conexión de Sensores (con Colores de Cable)

Coloca los 3 sensores al frente del chasis apuntando hacia el piso, separados aproximadamente 1 a 1.5 cm entre sí:
* **Sensor Izquierdo (`S_IZQ`)**: Detecta desvíos a la derecha.
* **Sensor Central (`S_CEN`)**: Es el que sigue la línea negra.
* **Sensor Derecho (`S_DER`)**: Detecta desvíos a la izquierda.

### Paso 1: Alimentación a la Mini Protoboard
* Del pin **5V de tu Arduino** saca un cable **ROJO Macho-Macho** y conéctalo a la línea roja/positiva `(+)` de la mini protoboard.
* Del pin **GND de tu Arduino** saca un cable **NEGRO Macho-Macho** y conéctalo a la línea azul/negativa `(-)` de la mini protoboard.

---

### Paso 2: Conectar el Sensor Izquierdo
| Pin del Sensor | Extremo Hembra | Extremo Macho (Destino) | Color Sugerido |
|---|---|---|---|
| **VCC** | Sensor Izquierdo | Línea `(+)` de la Protoboard | **Rojo** |
| **GND** | Sensor Izquierdo | Línea `(-)` de la Protoboard | **Negro** |
| **D0** | Sensor Izquierdo | Pin Digital **D2** del Arduino | **Amarillo** |
| **A0** | *Libre* | *Libre* | - |

---

### Paso 3: Conectar el Sensor Central
| Pin del Sensor | Extremo Hembra | Extremo Macho (Destino) | Color Sugerido |
|---|---|---|---|
| **VCC** | Sensor Central | Línea `(+)` de la Protoboard | **Rojo** |
| **GND** | Sensor Central | Línea `(-)` de la Protoboard | **Azul Oscuro** o **Marrón** |
| **D0** | Sensor Central | Pin Digital **D3** del Arduino | **Blanco** |
| **A0** | *Libre* | *Libre* | - |

---

### Paso 4: Conectar el Sensor Derecho
| Pin del Sensor | Extremo Hembra | Extremo Macho (Destino) | Color Sugerido |
|---|---|---|---|
| **VCC** | Sensor Derecho | Línea `(+)` de la Protoboard | **Rojo** |
| **GND** | Sensor Derecho | Línea `(-)` de la Protoboard | **Púrpura** o **Gris** |
| **D0** | Sensor Derecho | Pin Digital **D4** del Arduino | **Azul** o **Verde** |
| **A0** | *Libre* | *Libre* | - |

---

## 3. Conexión del Driver de Motores L298N y Batería de 9V

En tu Foto 2 ya se observa el L298N montado en la parte posterior con los cables hacia el Arduino. Asegúrate de verificar:

### A. Borneras de Alimentación (Parte Frontal/Lateral del L298N):
1. **Bornera `+12V` (o `VMS`)**:
   * Conecta el cable **ROJO (+)** del broche de la batería de 9V.
2. **Bornera `GND`**:
   * Conecta el cable **NEGRO (-)** del broche de la batería de 9V.
   * **¡PASO CRUCIAL (Tierra Compartida)!**: En esta misma bornera `GND`, coloca también un cable que vaya a la línea `(-)` de la protoboard (GND del Arduino). Si este cable falta, los motores no responderán correctamente.
3. **Bornera `+5V`**:
   * Se deja libre (el Arduino se alimenta de su propia toma o por USB mientras pruebas).
4. **Jumpers ENA y ENB**:
   * Asegúrate de que los dos puentes plásticos negros (jumpers) sobre los pines ENA y ENB del L298N estén colocados.

### B. Pines de Señal Lógica hacia el Arduino:
* **`IN1`** -> Pin Digital **D5** de Arduino (PWM Motor Izquierdo Adelante)
* **`IN2`** -> Pin Digital **D6** de Arduino (PWM Motor Izquierdo Reversa)
* **`IN3`** -> Pin Digital **D9** de Arduino (PWM Motor Derecho Adelante)
* **`IN4`** -> Pin Digital **D10** de Arduino (PWM Motor Derecho Reversa)

---

## 4. Cómo Usar el Sistema de Pruebas Automatizado

1. Conecta tu Arduino UNO a tu computadora con el cable USB azul.
2. Haz doble clic en el archivo **`iniciar_pruebas.bat`** (o abre una terminal y ejecuta `python tester.py`).
3. El sistema te mostrará los puertos COM disponibles y seleccionará tu Arduino.
4. Presiona la opción **[2]** para cargar el firmware de diagnóstico.
5. Presiona la opción **[3]** para abrir el monitor en tiempo real:
   * Verás en pantalla el estado de los sensores: `[ BLANCO ]` o `[ NEGRO ]`.
   * Pasa una hoja blanca y cinta aislante negra bajo cada sensor; si el sensor no cambia de estado, gira suavemente el tornillo del potenciómetro azul hasta que detecte el contraste.
   * Presiona las teclas **1**, **2** o **3** para confirmar que las ruedas giran hacia adelante.
6. Cuando todo esté verificado, selecciona la opción **[4]** para cargar el **Firmware Final Autónomo**.
7. Desconecta el cable USB, coloca el robot en el suelo sobre tu pista, conecta la batería de 9V... ¡y listo!
