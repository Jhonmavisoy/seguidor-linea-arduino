// ==========================================
// CONFIGURACIÓN DE PINES
// ==========================================

// Pines de los sensores seguidores de línea
#define sensorIzq 2
#define sensorCentro 3
#define sensorDer 4

// Pines del Puente H - Motor Izquierdo (Llanta 1)
#define ENA 5   // Pin PWM para velocidad izquierda
#define IN1 8   // Dirección 1
#define IN2 9   // Dirección 2

// Pines del Puente H - Motor Derecho (Llanta 2)
#define ENB 6   // Pin PWM para velocidad derecha
#define IN3 10  // Dirección 1
#define IN4 11  // Dirección 2

// ==========================================
// VARIABLES GLOBALES
// ==========================================
int velocidad = 155; // Ajustar la velocidad base (0 - 255)

void setup() {
  // Configurar pines de los sensores como entradas
  pinMode(sensorIzq, INPUT);
  pinMode(sensorCentro, INPUT);
  pinMode(sensorDer, INPUT);

  // Configurar pines de control de los motores como salidas
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Iniciar monitor serial para depuración
  Serial.begin(9600); 
}

void loop() {
  // Lectura de los sensores (Línea negra sobre fondo blanco)
  // 0 = No detecta línea, 1 = Detecta línea
  int izq = digitalRead(sensorIzq);
  int centro = digitalRead(sensorCentro);
  int der = digitalRead(sensorDer);

  // Imprimir en el monitor serial (útil para calibrar)
  Serial.print("Izq: ");
  Serial.print(izq);
  Serial.print(" | Centro: ");
  Serial.print(centro);
  Serial.print(" | Der: ");
  Serial.println(der);

  // ==========================================
  // LÓGICA DE MOVIMIENTO PARA 2 LLANTAS
  // ==========================================
  
  // 1. Si el sensor central detecta línea, avanza en línea recta
  if (centro == 1 && izq == 0 && der == 0) {
    avanzar();
  }
  // 2. Si se sale por la derecha (sensor izquierdo detecta), gira a la izquierda
  else if (izq == 1 && centro == 0) {
    girarIzquierda();
  }
  // 3. Si se sale por la izquierda (sensor derecho detecta), gira a la derecha
  else if (der == 1 && centro == 0) {
    girarDerecha();
  }
  // 4. Si detecta centro e izquierdo, giro suave o corrección a la izquierda
  else if (izq == 1 && centro == 1) {
    girarIzquierda();
  }
  // 5. Si detecta centro y derecho, giro suave o corrección a la derecha
  else if (der == 1 && centro == 1) {
    girarDerecha();
  }
  // 6. Si no detecta nada o detecta todo (fin de pista), se detiene
  else {
    detener();
  }
}

// ==========================================
// FUNCIONES DE CONTROL DE MOTORES
// ==========================================

void avanzar() { 
  analogWrite(ENA, velocidad);
  analogWrite(ENB, velocidad);

  // Llanta izquierda hacia adelante
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  // Llanta derecha hacia adelante
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void girarIzquierda() { 
  // La llanta derecha mantiene velocidad, la izquierda reduce (o invierte) para pivotar
  analogWrite(ENA, 100);
  analogWrite(ENB, velocidad);

  // Llanta izquierda hacia atrás
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  // Llanta derecha hacia adelante
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void girarDerecha() { 
  // La llanta izquierda mantiene velocidad, la derecha reduce (o invierte) para pivotar
  analogWrite(ENA, velocidad);
  analogWrite(ENB, 100);

  // Llanta izquierda hacia adelante
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  // Llanta derecha hacia atrás
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void detener() { 
  // Corta la energía en ambas llantas
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
