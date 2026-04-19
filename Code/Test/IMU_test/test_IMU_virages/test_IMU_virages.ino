#include "I2Cdev.h"
#include "MPU6050.h"
#include "Wire.h"
#include "config.h"

// Test virages IMU: gauche 90, droite 90, gauche 180, droite 180
// Verifier precision physique avec ruban ou repere au sol

MPU6050 mpu;
int16_t gx, gy, gz, ax, ay, az;
float angleX = 0;
unsigned long lastTime = 0;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  mpu.initialize();
  mpu.setXAccelOffset(IMU_X_ACCEL);
  mpu.setYAccelOffset(IMU_Y_ACCEL);
  mpu.setZAccelOffset(IMU_Z_ACCEL);
  mpu.setXGyroOffset(IMU_X_GYRO);
  mpu.setYGyroOffset(IMU_Y_GYRO);
  mpu.setZGyroOffset(IMU_Z_GYRO);

  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  stopMotors();
  lastTime = millis();
  delay(3000);

  Serial.println("Gauche 90");
  turnLeftIMU(90); stopMotors(); delay(2000);

  Serial.println("Droite 90");
  turnRightIMU(90); stopMotors(); delay(2000);

  Serial.println("Gauche 180");
  turnLeftIMU(180); stopMotors(); delay(2000);

  Serial.println("Droite 180");
  turnRightIMU(180); stopMotors();

  Serial.println("DONE");
  while(1);
}

void loop() {}

void updateAngle() {
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
  unsigned long now = millis();
  float dt = (now - lastTime) / 1000.0;
  lastTime = now;
  angleX += (gx / 131.0) * dt;
}

void turnLeftIMU(float targetDeg) {
  angleX = 0; lastTime = millis(); delay(10); angleX = 0; lastTime = millis();
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  while(abs(angleX) < targetDeg) {
    updateAngle();
    float remaining = targetDeg - abs(angleX);
    int spd = (remaining > TURN_SLOWDOWN_DEG) ? TURN_SPEED_MAX :
              max((int)map(remaining, 0, TURN_SLOWDOWN_DEG, TURN_SPEED_MIN, TURN_SPEED_MAX), TURN_SPEED_MIN);
    analogWrite(ENA, spd);
    analogWrite(ENB, map(spd, 0, TURN_SPEED_MAX, 0, PWM_RIGHT));
    Serial.print("L: "); Serial.println(angleX);
  }
}

void turnRightIMU(float targetDeg) {
  angleX = 0; lastTime = millis(); delay(10); angleX = 0; lastTime = millis();
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  while(angleX > -targetDeg) {
    updateAngle();
    float remaining = targetDeg - abs(angleX);
    int spd = (remaining > TURN_SLOWDOWN_DEG) ? TURN_SPEED_MAX :
              max((int)map(remaining, 0, TURN_SLOWDOWN_DEG, TURN_SPEED_MIN, TURN_SPEED_MAX), TURN_SPEED_MIN);
    analogWrite(ENA, spd);
    analogWrite(ENB, map(spd, 0, TURN_SPEED_MAX, 0, PWM_RIGHT));
    Serial.print("R: "); Serial.println(angleX);
  }
}

void stopMotors() {
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}