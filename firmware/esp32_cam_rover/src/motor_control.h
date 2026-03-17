#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <Arduino.h>

// Motor control functions
void initMotors();
void stopMotors();
void moveForward();
void moveReverse();
void turnLeft();
void turnRight();

// Low-level motor control
void setMotorLeft(int speed);   // speed: -255 to 255 (negative = reverse)
void setMotorRight(int speed);  // speed: -255 to 255 (negative = reverse)

#endif // MOTOR_CONTROL_H
