/*
 * =====================================================================
 * SEGUIDOR DE LÍNEA DE 2 RUEDAS (2WD) - ADAPTADO Y OPTIMIZADO
 * =====================================================================
 * Conexiones físicas:
 *   - Sensores:
 *       Sensor Izquierdo : Pin 2
 *       Sensor Central   : Pin 3
 *       Sensor Derecho   : Pin 4
 *
 *   - Driver Puente H L298N:
 *       Motor Izquierdo  : IN1 -> Pin 8,  IN2 -> Pin 9
 *       Motor Derecho    : IN3 -> Pin 10, IN4 -> Pin 11
 *       Control PWM      : ENA -> Pin 5,  ENB -> Pin 6
 * =====================================================================
 */

// Sensores Infrarrojos TCRT5000 (D0)
#define sensorIzq    2
#define sensorCentro 3
#define sensorDer    4

// Driver L298N - Motor Izquierdo
#define IN1 8
#define IN2 9

// Driver L298N - Motor Derecho
#define IN3 10
#define IN4 11

// Pines de Velocidad PWM (Enable)
#define ENA 5
#define ENB 6

// --- VELOCIDADES CALIBRADAS PARA 2 RUEDAS (0 - 255) ---
// En 2 ruedas, velocidades muy altas provocan derrape y pérdida de línea.
const int velAvanzar   = 140; // Velocidad para avanzar en recta
const int velGiroRap   = 150; // Rueda exterior en giro
const int velGiroLenta = 50;  // Rueda interior en curva (diferencial suave sin trompos)

void setup() {
  // Configuración de Sensores como entradas
  pinMode(sensorIzq, INPUT);
  pinMode(sensorCentro, INPUT);
  pinMode(sensorDer, INPUT);

  // Configuración de Motores como salidas
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Detener motores al iniciar por seguridad
  detener();

  // Monitor serial para depuración
  Serial.begin(9600);
  Serial.println("Robot Seguidor de Línea 2WD Listo");
  delay(1000);
}

void loop() {
  // Lectura de los 3 sensores
  // 1 = Detecta línea negra (o según calibración del potenciómetro)
  // 0 = Detecta fondo blanco
  int izq    = digitalRead(sensorIzq);
  int centro = digitalRead(sensorCentro);
  int der    = digitalRead(sensorDer);

  // Monitor Serial para ver el estado de cada sensor
  Serial.print("Izq: "); Serial.print(izq);
  Serial.print(" | Centro: "); Serial.print(centro);
  Serial.print(" | Der: "); Serial.println(der);

  // --- LÓGICA DE NAVEGACIÓN ---

  // CASO 1: Centrado en la línea (Solo el del centro detecta) -> Avanzar recto
  if (centro == 1 && izq == 0 && der == 0) {
    avanzar();
  }
  // CASO 2: La línea se desvía a la izquierda -> Girar a la izquierda
  else if (izq == 1 && der == 0) {
    girarIzquierda();
  }
  // CASO 3: La línea se desvía a la derecha -> Girar a la derecha
  else if (der == 1 && izq == 0) {
    girarDerecha();
  }
  // CASO 4: Si se perdió la línea por completo o todos ven blanco -> Detener
  else if (izq == 0 && centro == 0 && der == 0) {
    detener();
  }
  else {
    // Si hay una bifurcación o intersección
    detener();
  }
}

// --- FUNCIONES DE MOVIMIENTO PARA 2 RUEDAS ---

// AVANZAR: Ambas ruedas hacia adelante a velocidad equilibrada
void avanzar() {
  analogWrite(ENA, velAvanzar);
  analogWrite(ENB, velAvanzar);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// GIRAR A LA IZQUIERDA (Diferencial suave para 2 ruedas):
// La rueda derecha avanza rápido y la izquierda avanza lento.
// Esto produce una curva fluida sin trompos.
void girarIzquierda() {
  analogWrite(ENA, velGiroLenta); // Motor izquierdo lento
  analogWrite(ENB, velGiroRap);   // Motor derecho empuja

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// GIRAR A LA DERECHA (Diferencial suave para 2 ruedas):
// La rueda izquierda empuja rápido y la derecha avanza lento.
void girarDerecha() {
  analogWrite(ENA, velGiroRap);   // Motor izquierdo empuja
  analogWrite(ENB, velGiroLenta); // Motor derecho lento

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// DETENER: Desactiva los motores
void detener() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
