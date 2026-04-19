#include <Servo.h>
#include "config.h"

// Test servo cou MG996R
// Envoyer un angle via Serial Monitor (9600 baud, No line ending)
// pour trouver NECK_HOME et NECK_DROP

Servo servoNeck;

void setup() {
  Serial.begin(9600);
  servoNeck.attach(SERVO_NECK);
  servoNeck.write(NECK_HOME);
  Serial.println("TEST SERVO COU");
  Serial.print("Position actuelle NECK_HOME: ");
  Serial.println(NECK_HOME);
  Serial.println("Envoyer un angle (0-180) pour tester");
  Serial.println("Envoyer 'D' pour sequence depot complet");
}

void loop() {
  if(Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if(input == "D" || input == "d") {
      Serial.println("SEQUENCE DEPOT");
      servoNeck.attach(SERVO_NECK);
      servoNeck.write(NECK_HOME);
      delay(300);
      for(int pos = NECK_HOME; pos <= NECK_DROP; pos += 2) {
        servoNeck.write(pos); delay(20);
      }
      delay(800);
      for(int pos = NECK_DROP; pos >= NECK_HOME; pos -= 1) {
        servoNeck.write(pos); delay(15);
      }
      delay(300);
      servoNeck.detach();
      Serial.println("DONE");
    } else {
      int angle = input.toInt();
      if(angle >= 0 && angle <= 180) {
        servoNeck.write(angle);
        Serial.print("Position: "); Serial.println(angle);
      }
    }
  }
}