#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
========================================================================
SISTEMA DE CONFIGURACIÓN Y PRUEBAS AUTOMATIZADAS - SEGUIDOR DE LÍNEA
========================================================================
Detecta el Arduino por USB, sube el firmware de diagnóstico o final,
y ofrece un panel en tiempo real para calibrar sensores y probar motores.
"""

import sys
import os
import time
import subprocess
import serial
import serial.tools.list_ports
from colorama import init, Fore, Back, Style

init(autoreset=True)

ARDUINO_CLI_PATH = r"C:\Program Files\Arduino CLI\arduino-cli.exe"
BASE_DIR = os.path.dirname(os.path.abspath(__file__))
DIAGNOSTICO_DIR = os.path.join(BASE_DIR, "diagnostico")
SEGUIDOR_DIR = os.path.join(BASE_DIR, "seguidor_linea")

def limpiar_pantalla():
    os.system('cls' if os.name == 'nt' else 'clear')

def buscar_puertos():
    puertos = list(serial.tools.list_ports.comports())
    # Filtrar puertos relevantes (identificar posibles Arduinos / USB-Serial)
    candidatos = []
    for p in puertos:
        desc = p.description or ""
        hwid = p.hwid or ""
        # Marcar Arduinos o CH340 / CP210x / FTDI
        es_usb = any(x in (desc + hwid).upper() for x in ["CH340", "ARDUINO", "USB", "CP210", "FTDI"])
        es_bt = "BTHENUM" in hwid.upper() or "BLUETOOTH" in desc.upper()
        candidatos.append({
            "device": p.device,
            "desc": desc,
            "hwid": hwid,
            "es_usb": es_usb,
            "es_bt": es_bt
        })
    return candidatos

def seleccionar_puerto():
    limpiar_pantalla()
    print(Fore.CYAN + Style.BRIGHT + "=" * 65)
    print(Fore.YELLOW + Style.BRIGHT + "  DETECCIÓN DE ARDUINO UNO EN PUERTOS COM")
    print(Fore.CYAN + Style.BRIGHT + "=" * 65)
    
    puertos = buscar_puertos()
    if not puertos:
        print(Fore.RED + "\n[!] No se detectó ningún puerto COM conectado.")
        print(Fore.WHITE + "Por favor, conecta tu Arduino UNO con el cable USB a la computadora.")
        input(Fore.CYAN + "\nPresiona ENTER cuando lo hayas conectado para volver a escanear...")
        return seleccionar_puerto()

    print("\nPuertos COM detectados:")
    # Recomendar puertos USB prioritariamente
    usb_puertos = [p for p in puertos if p["es_usb"] or not p["es_bt"]]
    
    for i, p in enumerate(puertos):
        tag = ""
        color = Fore.WHITE
        if p["es_usb"]:
            tag = Fore.GREEN + " [RECOMENDADO - DISPOSITIVO USB]"
            color = Fore.GREEN + Style.BRIGHT
        elif p["es_bt"]:
            tag = Fore.LIGHTBLACK_EX + " (Bluetooth)"
            color = Fore.LIGHTBLACK_EX
            
        print(f"  {Fore.YELLOW}[{i+1}]{color} {p['device']} - {p['desc']}{tag}")

    print(Fore.CYAN + "\n" + "-" * 65)
    
    # Si hay un único puerto USB detectado, sugerirlo como predeterminado
    default_idx = None
    if len(usb_puertos) == 1:
        default_idx = puertos.index(usb_puertos[0]) + 1
        print(Fore.GREEN + f"-> Seleccionado automáticamente por defecto: {usb_puertos[0]['device']}")

    prompt_text = f"Elige el número del puerto (1-{len(puertos)})"
    if default_idx:
        prompt_text += f" [Enter para #{default_idx}]"
    prompt_text += " o 'R' para re-escanear: "

    opc = input(Fore.YELLOW + prompt_text).strip()
    if opc.upper() == 'R':
        return seleccionar_puerto()
    
    if opc == "" and default_idx:
        return puertos[default_idx - 1]["device"]

    try:
        idx = int(opc) - 1
        if 0 <= idx < len(puertos):
            return puertos[idx]["device"]
    except ValueError:
        pass

    print(Fore.RED + "Opción inválida.")
    time.sleep(1.5)
    return seleccionar_puerto()

def flashear_sketch(ruta_sketch, puerto, nombre_sketch):
    print(Fore.CYAN + f"\n[+] Compilando y subiendo {nombre_sketch} a {puerto}...")
    cmd = [
        ARDUINO_CLI_PATH,
        "compile",
        "--fqbn", "arduino:avr:uno",
        "--upload",
        "-p", puerto,
        ruta_sketch
    ]
    try:
        proceso = subprocess.run(cmd, capture_output=True, text=True)
        if proceso.returncode == 0:
            print(Fore.GREEN + Style.BRIGHT + f"[✓] ¡{nombre_sketch} subido con ÉXITO al Arduino en {puerto}!")
            time.sleep(2)
            return True
        else:
            print(Fore.RED + f"[X] Error al flashear:")
            print(proceso.stderr or proceso.stdout)
            input(Fore.YELLOW + "\nPresiona ENTER para continuar...")
            return False
    except Exception as e:
        print(Fore.RED + f"[X] Excepción: {e}")
        input(Fore.YELLOW + "\nPresiona ENTER para continuar...")
        return False

def monitor_diagnostico(puerto):
    limpiar_pantalla()
    print(Fore.CYAN + Style.BRIGHT + "=" * 65)
    print(Fore.YELLOW + Style.BRIGHT + f"  CALIBRACIÓN DE SENSORES Y PRUEBA DE MOTORES ({puerto})")
    print(Fore.CYAN + Style.BRIGHT + "=" * 65)
    print(Fore.WHITE + "Conectando al Arduino a 115200 baudios...")

    try:
        ser = serial.Serial(puerto, 115200, timeout=0.1)
        time.sleep(2) # Esperar reinicio automático del Arduino
    except Exception as e:
        print(Fore.RED + f"[X] No se pudo abrir el puerto {puerto}: {e}")
        input(Fore.YELLOW + "\nPresiona ENTER para volver al menú...")
        return

    import msvcrt # Para lectura de teclado no bloqueante en Windows

    print(Fore.GREEN + "[✓] Conectado. Recibiendo datos de telemetría...")
    print(Fore.WHITE + "\nInstrucciones de Calibración:")
    print(" 1. Pon una hoja blanca con una línea de cinta aislante negra bajo los sensores.")
    print(" 2. Observa abajo el estado de cada sensor en tiempo real.")
    print(" 3. Si el sensor no cambia de estado al pasar de blanco a negro, gira el")
    print("    pequeño tornillo del potenciómetro azul en el sensor hasta que cambie.\n")
    print(Fore.MAGENTA + "Teclas de control de motores:")
    print("  [1] Probar Rueda Izquierda       [2] Probar Rueda Derecha")
    print("  [3] Probar Ambos Adelante        [4] Probar Ambos Reversa")
    print("  [S] Detener motores              [Q] Salir al menú principal\n")

    estado_izq = 0
    estado_cen = 0
    estado_der = 0
    ultima_actualizacion = time.time()

    try:
        while True:
            # Leer teclado
            if msvcrt.kbhit():
                tecla = msvcrt.getch().decode('utf-8', errors='ignore')
                if tecla.upper() == 'Q':
                    ser.write(b's')
                    break
                elif tecla in ['1', '2', '3', '4', 's', 'S', '+', '-']:
                    ser.write(tecla.encode('utf-8'))
                    print(Fore.YELLOW + f" -> Comando de motor enviado: '{tecla}'")

            # Leer puerto serial
            linea = ser.readline().decode('utf-8', errors='ignore').strip()
            if linea.startswith("TELEM:"):
                partes = linea.replace("TELEM:", "").split(",")
                if len(partes) == 3:
                    try:
                        estado_izq = int(partes[0])
                        estado_cen = int(partes[1])
                        estado_der = int(partes[2])
                    except ValueError:
                        pass
            elif linea.startswith("MOTOR:"):
                print(Fore.CYAN + f" -> Respuesta Arduino: {linea}")

            # Refrescar barra visual cada 100ms
            if time.time() - ultima_actualizacion > 0.1:
                ultima_actualizacion = time.time()

                def formato_sensor(val, nombre):
                    # 1 = Línea Negra, 0 = Fondo Blanco
                    if val == 1:
                        return Fore.BLACK + Back.YELLOW + f" [ {nombre}: NEGRO (LÍNEA) ] " + Style.RESET_ALL
                    else:
                        return Fore.WHITE + Back.BLUE + f" [ {nombre}: BLANCO (FONDO) ] " + Style.RESET_ALL

                str_izq = formato_sensor(estado_izq, "IZQ (D2)")
                str_cen = formato_sensor(estado_cen, "CEN (D3)")
                str_der = formato_sensor(estado_der, "DER (D4)")

                sys.stdout.write(f"\r{str_izq}  {str_cen}  {str_der}   ")
                sys.stdout.flush()

    except KeyboardInterrupt:
        pass
    finally:
        ser.close()
        print(Fore.GREEN + "\n\nPuerto serial cerrado.")
        input(Fore.CYAN + "Presiona ENTER para volver al menú...")

def mostrar_guia_conexiones():
    limpiar_pantalla()
    guia = """
======================================================================
         GUÍA MAESTRA DE CONEXIONES CON CÓDIGO DE COLORES EXACTO
======================================================================

1. ALIMENTACIÓN PRINCIPAL Y PROTOBOARD (DISTRIBUCIÓN DE 5V Y GND)
----------------------------------------------------------------------
  * 5V Arduino    -> Cable ROJO Macho-Macho     -> Carril (+) de Protoboard
  * GND Arduino   -> Cable NEGRO Macho-Macho    -> Carril (-) de Protoboard

2. SENSORES INFRARROJOS (3 Módulos frente al suelo, de izq. a der.):
----------------------------------------------------------------------
  [ SENSOR IZQUIERDO ] (Cables Hembra en sensor -> Macho en destino):
    - Pin VCC -> Cable ROJO       -> Carril (+) de Protoboard
    - Pin GND -> Cable NEGRO      -> Carril (-) de Protoboard
    - Pin D0  -> Cable AMARILLO   -> Arduino Pin Digital D2
    - (Pin A0 queda libre)

  [ SENSOR CENTRAL ] (Cables Hembra en sensor -> Macho en destino):
    - Pin VCC -> Cable ROJO       -> Carril (+) de Protoboard
    - Pin GND -> Cable AZUL OSC.  -> Carril (-) de Protoboard
    - Pin D0  -> Cable BLANCO     -> Arduino Pin Digital D3
    - (Pin A0 queda libre)

  [ SENSOR DERECHO ] (Cables Hembra en sensor -> Macho en destino):
    - Pin VCC -> Cable ROJO       -> Carril (+) de Protoboard
    - Pin GND -> Cable PÚRPURA    -> Carril (-) de Protoboard
    - Pin D0  -> Cable AZUL       -> Arduino Pin Digital D4
    - (Pin A0 queda libre)

3. DRIVER DE MOTORES L298N:
----------------------------------------------------------------------
  * Bornera Alimentación:
    - Broche Batería 9V Cable ROJO (+)  -> Bornera +12V del L298N
    - Broche Batería 9V Cable NEGRO (-) -> Bornera GND del L298N
    - TIERRA COMÚN (¡OBLIGATORIO!):
      Cable Macho-Macho desde Bornera GND L298N -> Carril (-) Protoboard (GND)

  * Pines Lógicos L298N -> Arduino UNO (Jumper hembra-macho):
    - IN1 -> Cable NARANJA -> Arduino Pin D5 (PWM Motor Izq Adelante)
    - IN2 -> Cable AMARILLO-> Arduino Pin D6 (PWM Motor Izq Reversa)
    - IN3 -> Cable BLANCO  -> Arduino Pin D9 (PWM Motor Der Adelante)
    - IN4 -> Cable ROJO    -> Arduino Pin D10 (PWM Motor Der Reversa)
    * NOTA: Mantén los 2 puentes negros (jumpers) puestos en ENA y ENB.
======================================================================
"""
    print(Fore.CYAN + guia)
    input(Fore.YELLOW + "Presiona ENTER para volver al menú principal...")

def menu_principal():
    puerto_actual = None
    while True:
        limpiar_pantalla()
        print(Fore.CYAN + Style.BRIGHT + "=" * 65)
        print(Fore.YELLOW + Style.BRIGHT + "   SISTEMA DE CONTROL Y PUESTA A PUNTO - SEGUIDOR DE LÍNEA")
        print(Fore.CYAN + Style.BRIGHT + "=" * 65)
        if puerto_actual:
            print(Fore.GREEN + f"  Puerto seleccionado: {puerto_actual}")
        else:
            print(Fore.RED + "  Puerto: No seleccionado (Conecta tu Arduino por USB)")
        print(Fore.CYAN + "-" * 65)
        print(Fore.WHITE + "  [1] Seleccionar / Escanear Puerto COM del Arduino")
        print(Fore.WHITE + "  [2] Cargar Firmware de DIAGNÓSTICO al Arduino (Pruebas)")
        print(Fore.WHITE + "  [3] Abrir MONITOR EN VIVO (Calibrar Sensores y Probar Motores)")
        print(Fore.WHITE + "  [4] Cargar FIRMWARE FINAL AUTÓNOMO (Listo para la pista)")
        print(Fore.WHITE + "  [5] Ver Guía de Conexiones Paso a Paso con Colores")
        print(Fore.WHITE + "  [6] Salir")
        print(Fore.CYAN + "=" * 65)

        opc = input(Fore.YELLOW + "Selecciona una opción (1-6): ").strip()

        if opc == '1':
            puerto_actual = seleccionar_puerto()
        elif opc == '2':
            if not puerto_actual:
                puerto_actual = seleccionar_puerto()
            if puerto_actual:
                flashear_sketch(DIAGNOSTICO_DIR, puerto_actual, "Firmware de Diagnóstico")
        elif opc == '3':
            if not puerto_actual:
                puerto_actual = seleccionar_puerto()
            if puerto_actual:
                monitor_diagnostico(puerto_actual)
        elif opc == '4':
            if not puerto_actual:
                puerto_actual = seleccionar_puerto()
            if puerto_actual:
                flashear_sketch(SEGUIDOR_DIR, puerto_actual, "Firmware Final Autónomo")
        elif opc == '5':
            mostrar_guia_conexiones()
        elif opc == '6':
            print(Fore.GREEN + "\n¡Hasta luego!")
            break

if __name__ == "__main__":
    menu_principal()
