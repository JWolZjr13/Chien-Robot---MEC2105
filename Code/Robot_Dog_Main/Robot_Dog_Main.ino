#include <Servo.h>
#include <Adafruit_NeoPixel.h>
#include "I2Cdev.h"
#include "MPU6050.h"
#include "Wire.h"
#include "config.h"

// ===== OBJECTS =====
Servo servoNeck;
Servo servoTail;
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);
MPU6050 mpu;

// ===== GLOBALS =====
float cmPerSec = CM_PER_SEC;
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
  pinMode(BUTTON, INPUT_PULLUP);

  strip.begin();
  strip.setBrightness(30);
  strip.clear();
  strip.show();

  servoNeck.attach(SERVO_NECK);
  servoNeck.write(NECK_HOME);
  delay(500);
  servoNeck.detach();

  servoTail.attach(SERVO_TAIL);
  servoTail.write(TAIL_CENTER);
  delay(500);
  servoTail.detach();

  stopMotors();

  // Red blink — initializing
  for(int i = 0; i < 5; i++) {
    for(int j = 0; j < LED_COUNT; j++)
      strip.setPixelColor(j, strip.Color(50, 0, 0));
    strip.show();
    delay(500);
    strip.clear();
    strip.show();
    delay(500);
  }

  while(digitalRead(BUTTON) == LOW);
  delay(50);

  // Blue blink — waiting for button
  while(digitalRead(BUTTON) == HIGH) {
    for(int j = 0; j < LED_COUNT; j++)
      strip.setPixelColor(j, strip.Color(0, 0, 50));
    strip.show();
    delay(500);
    strip.clear();
    strip.show();
    delay(500);
  }
  delay(200);
  strip.clear();
  strip.show();
}

void loop() {
  driveForward(720);
  stopMotors();
  delay(300);

  turnLeftIMU(45);
  stopMotors();
  delay(300);

  driveForward(70);
  stopMotors();
  delay(300);

  dropToy();
  delay(300);

  driveReverse(150);
  stopMotors();
  delay(300);

  turnLeftIMU(80);
  stopMotors();
  delay(300);

  ledBlink3();
  delay(300);

  turnRightIMU(42);
  stopMotors();
  delay(300);

  driveForward(1150);
  stopMotors();
  delay(300);

  turnLeftIMU(130);
  stopMotors();
  delay(300);

  tailWag3();
  delay(300);

  delay(25000);

  turnRightIMU(45);
  stopMotors();
  delay(300);

  driveForward(644.4);
  stopMotors();
  delay(300);

  turnLeftIMU(450);
  stopMotors();
  delay(300);

  strip.clear();
  strip.show();
  while(1);
}

// ===== MOTOR CONTROL =====
void stopMotors() {
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void updateAngle() {
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
  unsigned long now = millis();
  float dt = (now - lastTime) / 1000.0;
  lastTime = now;
  angleX += (gx / 131.0) * dt;
}

void driveForward(float mm) {
  float cm = mm / 10.0;
  int ms = max(0, (int)((cm / cmPerSec) * 1000) - RAMP_TIME_MS);

  angleX = 0;
  lastTime = millis();
  delay(10);
  angleX = 0;
  lastTime = millis();

  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);

  for(int i = 0; i <= PWM_LEFT; i += 3) {
    analogWrite(ENA, i);
    analogWrite(ENB, map(i, 0, PWM_LEFT, 0, PWM_RIGHT));
    updateAngle();
    delay(15);
  }

  unsigned long start = millis();
  while(millis() - start < (unsigned long)ms) {
    updateAngle();
    float correction = angleX * STRAIGHT_KP;
    int leftPWM = constrain(PWM_LEFT + correction, 50, 180);
    int rightPWM = constrain(PWM_RIGHT - correction, 50, 180);
    analogWrite(ENA, leftPWM);
    analogWrite(ENB, rightPWM);
  }
}

void driveReverse(float mm) {
  float cm = mm / 10.0;
  int ms = max(0, (int)((cm / cmPerSec) * 1000) - RAMP_TIME_MS);

  angleX = 0;
  lastTime = millis();
  delay(10);
  angleX = 0;
  lastTime = millis();

  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);

  for(int i = 0; i <= PWM_LEFT; i += 3) {
    analogWrite(ENA, i);
    analogWrite(ENB, map(i, 0, PWM_LEFT, 0, PWM_RIGHT));
    updateAngle();
    delay(15);
  }

  unsigned long start = millis();
  while(millis() - start < (unsigned long)ms) {
    updateAngle();
    float correction = angleX * STRAIGHT_KP;
    int leftPWM = constrain(PWM_LEFT + correction, 50, 180);
    int rightPWM = constrain(PWM_RIGHT - correction, 50, 180);
    analogWrite(ENA, leftPWM);
    analogWrite(ENB, rightPWM);
  }
}

void turnLeftIMU(float targetDeg) {
  angleX = 0;
  lastTime = millis();
  delay(10);
  angleX = 0;
  lastTime = millis();

  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);

  while(abs(angleX) < targetDeg) {
    updateAngle();
    float remaining = targetDeg - abs(angleX);
    int spd;
    if(remaining > TURN_SLOWDOWN_DEG) {
      spd = TURN_SPEED_MAX;
    } else {
      spd = map(remaining, 0, TURN_SLOWDOWN_DEG, TURN_SPEED_MIN, TURN_SPEED_MAX);
      spd = max(spd, TURN_SPEED_MIN);
    }
    analogWrite(ENA, spd);
    analogWrite(ENB, map(spd, 0, TURN_SPEED_MAX, 0, PWM_RIGHT));
  }
}

void turnRightIMU(float targetDeg) {
  angleX = 0;
  lastTime = millis();
  delay(10);
  angleX = 0;
  lastTime = millis();

  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);

  while(angleX > -targetDeg) {
    updateAngle();
    float remaining = targetDeg - abs(angleX);
    int spd;
    if(remaining > TURN_SLOWDOWN_DEG) {
      spd = TURN_SPEED_MAX;
    } else {
      spd = map(remaining, 0, TURN_SLOWDOWN_DEG, TURN_SPEED_MIN, TURN_SPEED_MAX);
      spd = max(spd, TURN_SPEED_MIN);
    }
    analogWrite(ENA, spd);
    analogWrite(ENB, map(spd, 0, TURN_SPEED_MAX, 0, PWM_RIGHT));
  }
}

// ===== DROP TOY =====
void dropToy() {
  servoNeck.attach(SERVO_NECK);
  servoNeck.write(NECK_HOME);
  delay(300);
  for(int pos = NECK_HOME; pos <= NECK_DROP; pos += 2) {
    servoNeck.write(pos);
    delay(20);
  }
  delay(800);
  for(int pos = NECK_DROP; pos >= NECK_HOME; pos -= 1) {
    servoNeck.write(pos);
    delay(15);
  }
  delay(300);
  servoNeck.detach();
}

// ===== LED BLINK =====
void ledBlink3() {
  for(int i = 0; i < 3; i++) {
    for(int j = 0; j < LED_COUNT; j++) {
      strip.setPixelColor(j, strip.gamma32(strip.ColorHSV(j * 65536L / LED_COUNT)));
    }
    strip.show();
    delay(1000);
    strip.clear();
    strip.show();
    delay(1000);
  }
}

// ===== TAIL WAG =====
void tailWag3() {
  servoTail.attach(SERVO_TAIL);
  servoTail.write(TAIL_CENTER);
  delay(500);
  for(int cycle = 0; cycle < 3; cycle++) {
    servoTail.write(TAIL_LEFT);
    delay(300);
    servoTail.write(TAIL_RIGHT);
    delay(300);
  }
  servoTail.write(TAIL_CENTER);
  delay(300);
  servoTail.detach();
}