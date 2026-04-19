#include "I2Cdev.h"
#include "MPU6050.h"
#include "Wire.h"
#include "config.h"

// Test IMU: affiche l'angle de rotation en temps reel
// Tourner le robot a la main et verifier que l'angle change
// Valeur stable au repos = calibration OK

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

  if(mpu.testConnection()) {
    Serial.println("MPU6050 OK");
  } else {
    Serial.println("MPU6050 ERREUR - verifier le cablage");
    while(1);
  }

  lastTime = millis();
  Serial.println("Tourner le robot - angle affiché en temps reel");
}

void loop() {
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
  unsigned long now = millis();
  float dt = (now - lastTime) / 1000.0;
  lastTime = now;
  angleX += (gx / 131.0) * dt;

  Serial.print("Angle: ");
  Serial.println(angleX);
  delay(50);
}