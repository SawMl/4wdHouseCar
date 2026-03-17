#include "motor_control.h"
#include "config.h"

// Initialize motor control pins
void initMotors() {
    DEBUG_PRINTLN("Initializing motors...");
    
    // Configure left motor pins
    pinMode(MOTOR_LEFT_IN1, OUTPUT);
    pinMode(MOTOR_LEFT_IN2, OUTPUT);
    
    // Configure right motor pins
    pinMode(MOTOR_RIGHT_IN1, OUTPUT);
    pinMode(MOTOR_RIGHT_IN2, OUTPUT);
    
    // Optional: Configure PWM pins if using speed control
    // pinMode(MOTOR_LEFT_PWM, OUTPUT);
    // pinMode(MOTOR_RIGHT_PWM, OUTPUT);
    
    // Start with motors stopped
    stopMotors();
    
    DEBUG_PRINTLN("Motors initialized");
}

// Stop all motors
void stopMotors() {
    DEBUG_PRINTLN("STOP");
    digitalWrite(MOTOR_LEFT_IN1, LOW);
    digitalWrite(MOTOR_LEFT_IN2, LOW);
    digitalWrite(MOTOR_RIGHT_IN1, LOW);
    digitalWrite(MOTOR_RIGHT_IN2, LOW);
}

// Move forward
void moveForward() {
    DEBUG_PRINTLN("FORWARD");
    // Left motors forward
    digitalWrite(MOTOR_LEFT_IN1, HIGH);
    digitalWrite(MOTOR_LEFT_IN2, LOW);
    // Right motors forward
    digitalWrite(MOTOR_RIGHT_IN1, HIGH);
    digitalWrite(MOTOR_RIGHT_IN2, LOW);
}

// Move in reverse
void moveReverse() {
    DEBUG_PRINTLN("REVERSE");
    // Left motors reverse
    digitalWrite(MOTOR_LEFT_IN1, LOW);
    digitalWrite(MOTOR_LEFT_IN2, HIGH);
    // Right motors reverse
    digitalWrite(MOTOR_RIGHT_IN1, LOW);
    digitalWrite(MOTOR_RIGHT_IN2, HIGH);
}

// Turn left (left side reverse, right side forward)
void turnLeft() {
    DEBUG_PRINTLN("LEFT");
    // Left motors reverse or stop
    digitalWrite(MOTOR_LEFT_IN1, LOW);
    digitalWrite(MOTOR_LEFT_IN2, HIGH);
    // Right motors forward
    digitalWrite(MOTOR_RIGHT_IN1, HIGH);
    digitalWrite(MOTOR_RIGHT_IN2, LOW);
}

// Turn right (left side forward, right side reverse)
void turnRight() {
    DEBUG_PRINTLN("RIGHT");
    // Left motors forward
    digitalWrite(MOTOR_LEFT_IN1, HIGH);
    digitalWrite(MOTOR_LEFT_IN2, LOW);
    // Right motors reverse or stop
    digitalWrite(MOTOR_RIGHT_IN1, LOW);
    digitalWrite(MOTOR_RIGHT_IN2, HIGH);
}

// Low-level control for left motor
// Positive speed = forward, negative = reverse, 0 = stop
void setMotorLeft(int speed) {
    if (speed > 0) {
        digitalWrite(MOTOR_LEFT_IN1, HIGH);
        digitalWrite(MOTOR_LEFT_IN2, LOW);
    } else if (speed < 0) {
        digitalWrite(MOTOR_LEFT_IN1, LOW);
        digitalWrite(MOTOR_LEFT_IN2, HIGH);
    } else {
        digitalWrite(MOTOR_LEFT_IN1, LOW);
        digitalWrite(MOTOR_LEFT_IN2, LOW);
    }
}

// Low-level control for right motor
void setMotorRight(int speed) {
    if (speed > 0) {
        digitalWrite(MOTOR_RIGHT_IN1, HIGH);
        digitalWrite(MOTOR_RIGHT_IN2, LOW);
    } else if (speed < 0) {
        digitalWrite(MOTOR_RIGHT_IN1, LOW);
        digitalWrite(MOTOR_RIGHT_IN2, HIGH);
    } else {
        digitalWrite(MOTOR_RIGHT_IN1, LOW);
        digitalWrite(MOTOR_RIGHT_IN2, LOW);
    }
}
