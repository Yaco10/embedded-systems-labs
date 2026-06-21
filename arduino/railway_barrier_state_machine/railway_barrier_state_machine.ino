#include <Servo.h>

const int trigPin = 9;
const int echoPin = 10;

const int ledVerde = 2;
const int ledAmarillo = 3;
const int ledRojo = 4;

const int pinServo = 6;
const int BARRERA_ARRIBA = 0;
const int BARRERA_ABAJO = 90;

const int DISTANCIA_TREN = 20;

const unsigned long TIEMPO_ALERTA = 2000;
const unsigned long TIEMPO_BAJADA = 3000;
const unsigned long TIEMPO_SUBIDA = 3000;

enum Estado {
  LIBRE,
  ALERTA,
  BARRERA_BAJANDO,
  TREN_PASANDO,
  BARRERA_SUBIENDO
};

Servo barrera;
Estado estado = LIBRE;
unsigned long tiempoEstado = 0;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(ledVerde, OUTPUT);
  pinMode(ledAmarillo, OUTPUT);
  pinMode(ledRojo, OUTPUT);

  barrera.attach(pinServo);
  barrera.write(BARRERA_ARRIBA);
}

void loop() {
  int distancia = medirDistancia();

  bool trenDetectado = distancia > 0 && distancia <= DISTANCIA_TREN;

  switch (estado) {

    case LIBRE:
      digitalWrite(ledVerde, HIGH);
      digitalWrite(ledAmarillo, LOW);
      digitalWrite(ledRojo, LOW);

      barrera.write(BARRERA_ARRIBA);

      if (trenDetectado) {
        estado = ALERTA;
        tiempoEstado = millis();
      }

      break;

    case ALERTA:
      digitalWrite(ledVerde, LOW);
      digitalWrite(ledAmarillo, HIGH);
      digitalWrite(ledRojo, LOW);

      barrera.write(BARRERA_ARRIBA);

      if (millis() - tiempoEstado >= TIEMPO_ALERTA) {
        estado = BARRERA_BAJANDO;
        tiempoEstado = millis();
      }

      break;

    case BARRERA_BAJANDO:
      digitalWrite(ledVerde, LOW);
      digitalWrite(ledAmarillo, LOW);
      digitalWrite(ledRojo, HIGH);

      barrera.write(BARRERA_ABAJO);

      if (millis() - tiempoEstado >= TIEMPO_BAJADA) {
        estado = TREN_PASANDO;
      }

      break;

    case TREN_PASANDO:
      digitalWrite(ledVerde, LOW);
      digitalWrite(ledAmarillo, LOW);
      digitalWrite(ledRojo, HIGH);

      barrera.write(BARRERA_ABAJO);

      if (!trenDetectado) {
        estado = BARRERA_SUBIENDO;
        tiempoEstado = millis();
      }

      break;

    case BARRERA_SUBIENDO:
      digitalWrite(ledVerde, LOW);
      digitalWrite(ledAmarillo, LOW);
      digitalWrite(ledRojo, HIGH);

      barrera.write(BARRERA_ARRIBA);

      if (millis() - tiempoEstado >= TIEMPO_SUBIDA) {
        estado = LIBRE;
      }

      break;
  }
}

int medirDistancia() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duracion = pulseIn(echoPin, HIGH, 30000);

  if (duracion == 0) {
    return -1;
  }

  int distancia = duracion * 0.034 / 2;

  return distancia;
}
