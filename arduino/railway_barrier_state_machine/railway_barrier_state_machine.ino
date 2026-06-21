#include <Servo.h>

// Made by YacoR

const int emergencyButtonPin = 10;
const int buzzerPin = 9;

const int triggerPin = 7;
const int echoPin = 6;

const int greenLedPin = 2;
const int yellowLedPin = 3;
const int redLedPin = 4;

const int servoPin = 8;

const int TRAIN_DISTANCE_CM = 50;

const int BARRIER_UP = 0;
const int BARRIER_DOWN = 90;

Servo barrierServo;

enum CrossingState {
  FREE,
  ALERT,
  BARRIER_LOWERING,
  TRAIN_PASSING,
  BARRIER_RAISING,
  EMERGENCY
};

CrossingState state = FREE;

unsigned long stateStartTime = 0;

const unsigned long ALERT_TIME = 2000;
const unsigned long LOWERING_TIME = 3000;
const unsigned long RAISING_TIME = 3000;

unsigned long buzzerTime = 0;
bool buzzerOn = false;

const unsigned long BUZZER_INTERVAL = 300;
const int BUZZER_FREQUENCY = 1000;

void setup() {
  pinMode(triggerPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(greenLedPin, OUTPUT);
  pinMode(yellowLedPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);

  pinMode(buzzerPin, OUTPUT);

  pinMode(emergencyButtonPin, INPUT);

  barrierServo.attach(servoPin);
  barrierServo.write(BARRIER_UP);
}

void loop() {
  int distance = measureDistance();

  bool trainDetected = distance > 0 && distance <= TRAIN_DISTANCE_CM;

  checkEmergency();
  updateState(trainDetected);
  updateBuzzer();
}

void updateState(bool trainDetected) {
  switch (state) {

    case FREE:
      digitalWrite(greenLedPin, HIGH);
      digitalWrite(yellowLedPin, LOW);
      digitalWrite(redLedPin, LOW);

      barrierServo.write(BARRIER_UP);

      if (trainDetected) {
        state = ALERT;
        stateStartTime = millis();
      }

      break;

    case ALERT:
      digitalWrite(greenLedPin, LOW);
      digitalWrite(yellowLedPin, HIGH);
      digitalWrite(redLedPin, LOW);

      barrierServo.write(BARRIER_UP);

      if (!trainDetected) {
        state = FREE;
      }
      else if (millis() - stateStartTime >= ALERT_TIME) {
        state = BARRIER_LOWERING;
        stateStartTime = millis();
      }

      break;

    case BARRIER_LOWERING:
      digitalWrite(greenLedPin, LOW);
      digitalWrite(yellowLedPin, LOW);
      digitalWrite(redLedPin, HIGH);

      barrierServo.write(BARRIER_DOWN);

      if (millis() - stateStartTime >= LOWERING_TIME) {
        state = TRAIN_PASSING;
      }

      break;

    case TRAIN_PASSING:
      digitalWrite(greenLedPin, LOW);
      digitalWrite(yellowLedPin, LOW);
      digitalWrite(redLedPin, HIGH);

      barrierServo.write(BARRIER_DOWN);

      if (!trainDetected) {
        state = BARRIER_RAISING;
        stateStartTime = millis();
      }

      break;

    case BARRIER_RAISING:
      digitalWrite(greenLedPin, LOW);
      digitalWrite(yellowLedPin, HIGH);
      digitalWrite(redLedPin, LOW);

      barrierServo.write(BARRIER_UP);

      if (millis() - stateStartTime >= RAISING_TIME) {
        state = FREE;
      }

      break;

    case EMERGENCY:
      digitalWrite(greenLedPin, LOW);
      digitalWrite(yellowLedPin, LOW);
      digitalWrite(redLedPin, HIGH);

      barrierServo.write(BARRIER_DOWN);

      if (digitalRead(emergencyButtonPin) == LOW) {
        state = FREE;
      }

      break;
  }
}

void updateBuzzer() {
  bool shouldBeep =
    state == ALERT ||
    state == BARRIER_LOWERING ||
    state == TRAIN_PASSING ||
    state == EMERGENCY;

  if (!shouldBeep) {
    noTone(buzzerPin);
    buzzerOn = false;
    return;
  }

  if (millis() - buzzerTime >= BUZZER_INTERVAL) {
    buzzerTime = millis();
    buzzerOn = !buzzerOn;

    if (buzzerOn) {
      tone(buzzerPin, BUZZER_FREQUENCY);
    } else {
      noTone(buzzerPin);
    }
  }
}

void checkEmergency() {
  int emergencyButtonState = digitalRead(emergencyButtonPin);

  if (state != EMERGENCY && emergencyButtonState == HIGH) {
    state = EMERGENCY;
  }
}

int measureDistance() {
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);

  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  int distance = duration * 0.034 / 2;

  return distance;
}
