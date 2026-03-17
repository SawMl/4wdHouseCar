#ifndef CONFIG_H
#define CONFIG_H

// ====================================
// Wi-Fi Configuration
// ====================================
// IMPORTANT: Update these with your network credentials
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

// ====================================
// Motor Control Pin Assignments
// ====================================
// TB6612FNG Motor Driver Pins
// CRITICAL: ESP32-CAM has limited GPIO and some are boot-sensitive
// These pins have been carefully chosen to avoid boot issues

// Left Motor Pair (Channel A on TB6612)
#define MOTOR_LEFT_IN1  12   // AIN1 - GPIO12 (safe, low at boot)
#define MOTOR_LEFT_IN2  13   // AIN2 - GPIO13 (safe, low at boot)

// Right Motor Pair (Channel B on TB6612)
#define MOTOR_RIGHT_IN1 14   // BIN1 - GPIO14 (safe, outputs PWM at boot)
#define MOTOR_RIGHT_IN2 15   // BIN2 - GPIO15 (safe, outputs PWM at boot)

// PWM channels for speed control (optional for Phase 1)
// If not using PWM speed control, tie PWMA and PWMB to 3.3V on TB6612
#define MOTOR_LEFT_PWM  2    // PWMA - GPIO2 (on-board LED, but usable)
#define MOTOR_RIGHT_PWM 14   // PWMB - can share with IN1 or use separate pin

// Standby pin (connect to 3.3V or control via GPIO)
// For simplicity, wire STBY on TB6612 to 3.3V directly
// #define MOTOR_STBY 16

// ====================================
// Motor Speed Settings
// ====================================
#define MOTOR_SPEED_DEFAULT 255  // Full speed (0-255)
#define MOTOR_SPEED_TURN 200     // Speed during turns

// ====================================
// Camera Configuration
// ====================================
// Camera model - AI Thinker ESP32-CAM
#define CAMERA_MODEL_AI_THINKER

// Frame size options:
// FRAMESIZE_QVGA (320x240)
// FRAMESIZE_VGA (640x480)
// FRAMESIZE_SVGA (800x600)
// FRAMESIZE_XGA (1024x768)
#define CAMERA_FRAME_SIZE FRAMESIZE_VGA

// JPEG quality (0-63, lower means higher quality)
#define CAMERA_JPEG_QUALITY 12

// ====================================
// Server Configuration
// ====================================
#define SERVER_PORT 80
#define STREAM_BOUNDARY "123456789000000000000987654321"

// ====================================
// Safety Settings
// ====================================
#define ENABLE_BROWNOUT_DETECTOR true
#define MOTOR_TIMEOUT_MS 5000  // Auto-stop motors after 5 seconds of no command

// ====================================
// Debug Settings
// ====================================
#define DEBUG_ENABLED true
#define DEBUG_SERIAL Serial

#if DEBUG_ENABLED
  #define DEBUG_PRINT(x) DEBUG_SERIAL.print(x)
  #define DEBUG_PRINTLN(x) DEBUG_SERIAL.println(x)
#else
  #define DEBUG_PRINT(x)
  #define DEBUG_PRINTLN(x)
#endif

#endif // CONFIG_H
