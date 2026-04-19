#include "config.h"

// Avance pendant 5 secondes exactement
// Mesurer la distance avec un ruban à mesurer
// CM_PER_SEC = distance_cm / 5

void setup() {
  Serial.begin(9600);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  stopMotors();
  Serial.println("CALIBRATION VITESSE - debut dans 3s");
  Serial.println("Mesurer la distance apres arret");
  delay(3000);

  Serial.println("GO - 5 secondes");
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  analogWrite(ENA, PWM_LEFT);
  analogWrite(ENB, PWM_RIGHT);
  delay(5000);
  stopMotors();

  Serial.println("STOP - mesurer maintenant");
  Serial.print("CM_PER_SEC = distance_cm / 5");
  while(1);
}

void loop() {}

void stopMotors() {
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}