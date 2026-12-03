/*
 * =====================================================================
 * FIRMWARE DE DIAGNÓSTICO Y CALIBRACIÓN - SEGUIDOR DE LÍNEA (3 SENSORES)
 * =====================================================================
 * Pines de Sensores Digitales:
 *   - Sensor Izquierdo: Pin D2
 *   - Sensor Central:   Pin D3
 *   - Sensor Derecho:   Pin D4
 *
 * Pines de Driver L298N (Motores):
 *   - Motor Izquierdo: IN1 -> D8, IN2 -> D9
 *   - Motor Derecho:   IN3 -> D10, IN4 -> D11
 *   - Pines PWM:       ENA -> D5, ENB -> D6
 * =====================================================================
 */

const int PIN_SENSOR_IZQ = 2;
const int PIN_SENSOR_CEN = 3;
const int PIN_SENSOR_DER = 4;

const int PIN_ENA = 5;
const int PIN_ENB = 6;
const int PIN_IN1 = 8;
const int PIN_IN2 = 9;
const int PIN_IN3 = 10;
const int PIN_IN4 = 11;

// Variables de velocidad de prueba (0 a 255)
int testSpeed = 160;

void setup() {
  Serial.begin(115200);
  while (!Serial) { ; } // Esperar conexión serial en algunos modelos

  // Configurar sensores como entradas
  pinMode(PIN_SENSOR_IZQ, INPUT);
  pinMode(PIN_SENSOR_CEN, INPUT);
  pinMode(PIN_SENSOR_DER, INPUT);

  // Configurar pines de motor como salidas
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_IN3, OUTPUT);
  pinMode(PIN_IN4, OUTPUT);

  pinMode(PIN_ENA, OUTPUT);
  pinMode(PIN_ENB, OUTPUT);

  detenerMotores();
  Serial.println(F("DIAG_READY"));
}

void detenerMotores() {
  analogWrite(PIN_ENA, 0);
  analogWrite(PIN_ENB, 0);
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, LOW);
  digitalWrite(PIN_IN3, LOW);
  digitalWrite(PIN_IN4, LOW);
}

void motorIzquierdoAdelante() {
  analogWrite(PIN_ENA, testSpeed);
  digitalWrite(PIN_IN1, HIGH);
  digitalWrite(PIN_IN2, LOW);
}

void motorIzquierdoAtras() {
  analogWrite(PIN_ENA, testSpeed);
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, HIGH);
}

void motorDerechoAdelante() {
  analogWrite(PIN_ENB, testSpeed);
  digitalWrite(PIN_IN3, HIGH);
  digitalWrite(PIN_IN4, LOW);
}

void motorDerechoAtras() {
  analogWrite(PIN_ENB, testSpeed);
  digitalWrite(PIN_IN3, LOW);
  digitalWrite(PIN_IN4, HIGH);
}

void avanzarAmbos() {
  motorIzquierdoAdelante();
  motorDerechoAdelante();
}

void retrocederAmbos() {
  motorIzquierdoAtras();
  motorDerechoAtras();
}

unsigned long ultimoEnvio = 0;

void loop() {
  // Procesar comandos desde la PC
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    switch (cmd) {
      case '1': // Probar motor izquierdo adelante 800ms
        motorIzquierdoAdelante();
        delay(800);
        detenerMotores();
        Serial.println(F("MOTOR:IZQ_OK"));
        break;
      case '2': // Probar motor derecho adelante 800ms
        motorDerechoAdelante();
        delay(800);
        detenerMotores();
        Serial.println(F("MOTOR:DER_OK"));
        break;
      case '3': // Probar ambos adelante 800ms
        avanzarAmbos();
        delay(800);
        detenerMotores();
        Serial.println(F("MOTOR:AVANZAR_OK"));
        break;
      case '4': // Probar ambos reversa 800ms
        retrocederAmbos();
        delay(800);
        detenerMotores();
        Serial.println(F("MOTOR:REVERSA_OK"));
        break;
      case 'S':
      case 's': // Detener inmediatamente
        detenerMotores();
        Serial.println(F("MOTOR:STOP"));
        break;
      case '+': // Aumentar velocidad
        testSpeed = min(255, testSpeed + 20);
        Serial.print(F("SPEED:"));
        Serial.println(testSpeed);
        break;
      case '-': // Reducir velocidad
        testSpeed = max(80, testSpeed - 20);
        Serial.print(F("SPEED:"));
        Serial.println(testSpeed);
        break;
    }
  }

  // Enviar lecturas de sensores cada 80 ms
  if (millis() - ultimoEnvio >= 80) {
    ultimoEnvio = millis();
    int valIzq = digitalRead(PIN_SENSOR_IZQ);
    int valCen = digitalRead(PIN_SENSOR_CEN);
    int valDer = digitalRead(PIN_SENSOR_DER);

    // Formato: TELEM:IZQ,CEN,DER
    Serial.print(F("TELEM:"));
    Serial.print(valIzq);
    Serial.print(F(","));
    Serial.print(valCen);
    Serial.print(F(","));
    Serial.println(valDer);
  }
}
