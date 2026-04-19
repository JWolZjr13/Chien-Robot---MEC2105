#include "config.h"

// Test moteurs: avance 2s, stop, recule 2s, stop, tourne gauche 2s, stop, tourne droite 2s
// Ajuster PWM_LEFT et PWM_RIGHT dans config.h jusqu'à ligne droite parfaite

void setup() {
  Serial.begin(9600);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  stopMotors();
  Serial.println("TEST MOTEURS - debut dans 3s");
  delay(3000);

  Serial.println("AVANCE");
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  analogWrite(ENA, PWM_LEFT);
  analogWrite(ENB, PWM_RIGHT);
  delay(2000);
  stopMotors();
  delay(1000);

  Serial.println("RECULE");
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, PWM_LEFT);
  analogWrite(ENB, PWM_RIGHT);
  delay(2000);
  stopMotors();
  delay(1000);

  Serial.println("TOURNE GAUCHE");
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  analogWrite(ENA, PWM_LEFT);
  analogWrite(ENB, PWM_RIGHT);
  delay(2000);
  stopMotors();
  delay(1000);

  Serial.println("TOURNE DROITE");
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, PWM_LEFT);
  analogWrite(ENB, PWM_RIGHT);
  delay(2000);
  stopMotors();

  Serial.println("DONE");
  while(1);
}

void loop() {}

void stopMotors() {
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}