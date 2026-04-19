#ifndef CONFIG_H
#define CONFIG_H

// ===== PINS =====
#define ENA 3
#define ENB 11
#define IN1 8
#define IN2 7
#define IN3 4
#define IN4 2
#define SERVO_NECK 6
#define SERVO_TAIL 5
#define LED_PIN 13
#define LED_COUNT 15
#define BUTTON 12

// ===== MOTOR CALIBRATION =====
#define PWM_LEFT 100
#define PWM_RIGHT 135
#define CM_PER_SEC 11.03
#define RAMP_TIME_MS 500

// ===== IMU =====
#define STRAIGHT_KP 0.4
#define TURN_SPEED_MAX 100
#define TURN_SPEED_MIN 35
#define TURN_SLOWDOWN_DEG 70

// ===== IMU OFFSETS =====
#define IMU_X_ACCEL -7384
#define IMU_Y_ACCEL 229
#define IMU_Z_ACCEL 2647
#define IMU_X_GYRO 54
#define IMU_Y_GYRO -17
#define IMU_Z_GYRO -5

// ===== SERVO CALIBRATION =====
#define NECK_HOME 65
#define NECK_DROP 170
#define TAIL_CENTER 90
#define TAIL_LEFT 140
#define TAIL_RIGHT 40

#endif