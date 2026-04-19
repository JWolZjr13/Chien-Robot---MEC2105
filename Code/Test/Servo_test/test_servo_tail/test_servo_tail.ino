#include <Servo.h>
#include "config.h"

// Test servo queue SG90
// Envoyer un angle via Serial Monitor (9600 baud, No line ending)
// pour trouver TAIL_CENTER, TAIL_LEFT, TAIL_RIGHT
// Envoyer 'W' pour sequence wag complete

Servo servoTail;

void setup() {
  Serial.begin(9600);
  servoTail.attach(SERVO_TAIL);
  servoTail.write(TAIL_CENTER);
  Serial.println("TEST SERVO QUEUE");
  Serial.print("Position actuelle TAIL_CENTER: ");
  Serial.println(TAIL_CENTER);
  Serial.println("Envoyer un angle (0-180) pour tester");
  Serial.println("Envoyer 'W' pour sequence wag complete");
}

void loop() {
  if(Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if(input == "W" || input == "w") {
      Serial.println("SEQUENCE WAG");
      servoTail.attach(SERVO_TAIL);
      servoTail.write(TAIL_CENTER);
      delay(500);
      for(int cycle = 0; cycle < 3; cycle++) {
        servoTail.write(TAIL_LEFT); delay(300);
        servoTail.write(TAIL_RIGHT); delay(300);
      }
      servoTail.write(TAIL_CENTER);
      delay(300);
      servoTail.detach();
      Serial.println("DONE");
    } else {
      int angle = input.toInt();
      if(angle >= 0 && angle <= 180) {
        servoTail.write(angle);
        Serial.print("Position: "); Serial.println(angle);
      }
    }
  }
}