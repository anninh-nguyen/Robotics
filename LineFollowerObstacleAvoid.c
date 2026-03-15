#include <Wire.h>
#include "TRSensors.h"
#define NUM_SENSORS 5
TRSensors trs = TRSensors();
unsigned int sensorValues[NUM_SENSORS];
#define PWMA 6 // Left motor PWM
#define AIN2 A0 // Left motor direction
#define AIN1 A1
#define PWMB 5 // Right motor PWM
#define BIN1 A2 // Right motor direction
#define BIN2 A3
#define ECHO 2
#define TRIG 3
int BaseSpeed = 30; // Default speed (0–255)
float Kp = 0.03; // Line following sensitivity
unsigned long lastCheck = 0;
int Distance = 0;
void setup() {
 Wire.begin();
 pinMode(ECHO, INPUT);
 pinMode(TRIG, OUTPUT);
 pinMode(PWMA, OUTPUT);
 pinMode(PWMB, OUTPUT);
 pinMode(AIN1, OUTPUT);
 pinMode(AIN2, OUTPUT);
 pinMode(BIN1, OUTPUT);
 pinMode(BIN2, OUTPUT);
 // Stop motors at start
 stop();
 delay(1000);
 // Calibrate line sensors
 for (int i = 0; i < 400; i++) {
 trs.calibrate();
 }
}
void loop() {
 // Measure distance every 100 ms
 if (millis() - lastCheck > 100) {
 lastCheck = millis();
 Distance = Distance_test();
 }
 // === OBSTACLE DETECTED ===
 if (Distance < 6 && Distance > 0) {
 avoidObstacle();
 return; 
 }
 // === LINE FOLLOWING ===
 unsigned int position = trs.readLine(sensorValues);
 int error = (int)position - 2000; // 0–4000, center ≈ 2000
 // Check if the line is visible (any sensor sees black)
 bool lineDetected = false;
 for (int i = 0; i < NUM_SENSORS; i++) {
 if (sensorValues[i] < 800) { 
 lineDetected = true;
 break;
 }
 }
 int leftSpeed, rightSpeed;
 if (lineDetected) {
 int turn = (int)(Kp * error);
 leftSpeed = BaseSpeed + turn;
 rightSpeed = BaseSpeed - turn;
 } else {
 // --- Line lost: move straight slowly ---
 leftSpeed = 30;
 rightSpeed = 30;
 setMotorSpeed(leftSpeed, rightSpeed);
 }
 // Limit motor speeds
 leftSpeed = constrain(leftSpeed, 0, 255);
 rightSpeed = constrain(rightSpeed, 0, 255);
 // Apply motor speeds
 setMotorSpeed(leftSpeed, rightSpeed);
}
// === OBSTACLE AVOIDANCE BEHAVIOR ===
void avoidObstacle() {
 stop();
 delay(200);
 left();
 delay(500);
 forward();
 delay(1800);
 right();
 delay(900);
 forward();
 delay(2200);
 //right();
 //delay(600);
 //forward();
 //delay(1000);
 stop();
 delay(500);
}
// === MOTOR CONTROL FUNCTIONS ===
// Set motor speeds for both sides
void setMotorSpeed(int leftSpeed, int rightSpeed) {
 digitalWrite(AIN1, LOW);
 digitalWrite(AIN2, HIGH);
 digitalWrite(BIN1, LOW);
 digitalWrite(BIN2, HIGH);
 analogWrite(PWMA, leftSpeed);
 analogWrite(PWMB, rightSpeed);
}
// Move forward
void forward() {
 setMotorSpeed(BaseSpeed, BaseSpeed);
}
// Move backward
void backward() {
 analogWrite(PWMA, BaseSpeed);
 analogWrite(PWMB, BaseSpeed);
 digitalWrite(AIN1, HIGH);
 digitalWrite(AIN2, LOW);
 digitalWrite(BIN1, HIGH);
 digitalWrite(BIN2, LOW);
}
// Turn left in place
void left() {
 analogWrite(PWMA, BaseSpeed);
 analogWrite(PWMB, BaseSpeed);
 digitalWrite(AIN1, HIGH);
 digitalWrite(AIN2, LOW);
 digitalWrite(BIN1, LOW);
 digitalWrite(BIN2, HIGH);
}
// Turn right in place
void right() {
 analogWrite(PWMA, BaseSpeed);
 analogWrite(PWMB, BaseSpeed);
 digitalWrite(AIN1, LOW);
 digitalWrite(AIN2, HIGH);
 digitalWrite(BIN1, HIGH);
 digitalWrite(BIN2, LOW);
}
// Stop both motors
void stop() {
 analogWrite(PWMA, 0);
 analogWrite(PWMB, 0);
 digitalWrite(AIN1, LOW);
 digitalWrite(AIN2, LOW);
 digitalWrite(BIN1, LOW);
 digitalWrite(BIN2, LOW);
}
// === ULTRASONIC DISTANCE MEASUREMENT ===
int Distance_test() {
 digitalWrite(TRIG, LOW);
 delayMicroseconds(2);
 digitalWrite(TRIG, HIGH);
 delayMicroseconds(10);
 digitalWrite(TRIG, LOW);
 long duration = pulseIn(ECHO, HIGH, 20000); // Timeout = 20 ms
 if (duration == 0) return 999; // No echo detected
 return duration / 58; // Convert to centimeters
}