# ESP32-CAM Rover Firmware

This directory contains the firmware for the RoverOS ESP32-CAM rover.

---

## 🚀 Quick Start

### Prerequisites
- PlatformIO IDE (recommended) or Arduino IDE
- CP2102 USB-to-TTL adapter
- ESP32-CAM board

### Configuration

1. **Set Wi-Fi Credentials**
   ```cpp
   // Edit src/config.h
   #define WIFI_SSID "YourNetworkName"
   #define WIFI_PASSWORD "YourPassword"
   ```

2. **Verify Pin Assignments** (Optional)
   ```cpp
   // In src/config.h - only change if you know what you're doing
   #define MOTOR_LEFT_IN1  12
   #define MOTOR_LEFT_IN2  13
   #define MOTOR_RIGHT_IN1 14
   #define MOTOR_RIGHT_IN2 15
   ```

### Build & Upload

**Using PlatformIO:**
```bash
cd esp32_cam_rover
pio run              # Build
pio run -t upload    # Upload
pio device monitor   # Serial monitor
```

**Using Arduino IDE:**
1. File → Open → Select main.cpp
2. Tools → Board → AI Thinker ESP32-CAM
3. Tools → Port → Select your CP2102 port
4. Click Upload

### First Run

1. Connect to serial monitor (115200 baud)
2. Look for Wi-Fi connection message
3. Note the IP address
4. Open browser to `http://<IP_ADDRESS>`
5. You should see the control interface

---

## 📁 Project Structure

```
esp32_cam_rover/
├── platformio.ini          # PlatformIO config
├── src/
│   ├── main.cpp           # Main firmware entry point
│   ├── config.h           # Configuration (Wi-Fi, pins, camera)
│   ├── motor_control.h    # Motor control header
│   ├── motor_control.cpp  # Motor control implementation
│   └── web_ui.h           # Embedded HTML interface
└── README.md              # This file
```

---

## 🔧 Configuration Options

### Camera Settings (config.h)

```cpp
// Frame size - balance quality vs. performance
#define CAMERA_FRAME_SIZE FRAMESIZE_VGA  
// Options: FRAMESIZE_QVGA, FRAMESIZE_VGA, FRAMESIZE_SVGA, FRAMESIZE_XGA

// JPEG quality (0-63, lower = better quality)
#define CAMERA_JPEG_QUALITY 12
```

### Motor Settings (config.h)

```cpp
// Default motor speed (0-255, currently digital only)
#define MOTOR_SPEED_DEFAULT 255

// Pin assignments - safe for ESP32-CAM
#define MOTOR_LEFT_IN1  12
#define MOTOR_LEFT_IN2  13
#define MOTOR_RIGHT_IN1 14
#define MOTOR_RIGHT_IN2 15
```

### Debug Settings (config.h)

```cpp
// Enable debug output to serial
#define DEBUG_ENABLED true  // Set false for production
```

---

## 🎮 API Endpoints

The firmware exposes these HTTP endpoints:

| Endpoint | Method | Description |
|----------|--------|-------------|
| `/` | GET | Main control interface (HTML) |
| `/stream` | GET | MJPEG camera stream |
| `/forward` | POST | Move forward |
| `/reverse` | POST | Move reverse |
| `/left` | POST | Turn left |
| `/right` | POST | Turn right |
| `/stop` | POST | Stop all motors |

### Example Usage

```bash
# Using curl
curl -X POST http://192.168.1.100/forward
curl -X POST http://192.168.1.100/stop

# Using JavaScript fetch
fetch('/forward', { method: 'POST' });
```

---

## 🔌 Hardware Dependencies

### Required Connections

**Motor Driver (TB6612FNG):**
- GPIO 12 → AIN1 (Left motor control 1)
- GPIO 13 → AIN2 (Left motor control 2)
- GPIO 14 → BIN1 (Right motor control 1)
- GPIO 15 → BIN2 (Right motor control 2)
- 3.3V → VCC (Logic power)
- 3.3V → STBY (Enable driver)
- 3.3V → PWMA (Full speed left)
- 3.3V → PWMB (Full speed right)

**Power:**
- 5V regulated → ESP32-CAM 5V pin
- Common ground between all components

See [../../docs/WIRING.md](../../docs/WIRING.md) for complete wiring diagram.

---

## 🐛 Troubleshooting

### Won't Upload
- Ensure GPIO 0 grounded during upload
- Press RST button before clicking Upload
- Check CP2102 drivers installed

### No Serial Output
- Remove GPIO 0 jumper after upload
- Press RST button
- Verify baud rate: 115200

### Can't Connect to Wi-Fi
- Verify SSID and password in config.h
- ESP32 only supports 2.4GHz networks
- Check serial output for error messages

### Camera Stream Not Working
- Check camera ribbon cable connection
- Verify adequate power supply (5V, >500mA)
- Add capacitor across power pins if brownouts occur

### Motors Not Moving
- Verify TB6612 powered (VM = 5-6V)
- Check STBY pin is HIGH (3.3V)
- Test motors directly to verify they work
- Check common ground connection

See [../../docs/TROUBLESHOOTING.md](../../docs/TROUBLESHOOTING.md) for comprehensive guide.

---

## 🔄 Extending the Firmware

### Add PWM Speed Control

Currently motors are ON/OFF only. To add speed control:

1. **Configure PWM channels:**
   ```cpp
   // In motor_control.cpp, initMotors()
   ledcSetup(0, 5000, 8);  // Channel 0, 5kHz, 8-bit
   ledcAttachPin(MOTOR_LEFT_PWM, 0);
   ```

2. **Set motor speed:**
   ```cpp
   ledcWrite(0, speed);  // 0-255
   ```

### Add Battery Monitoring

Use ESP32 ADC to monitor battery voltage:

```cpp
#define BATTERY_PIN 33  // ADC1 channel

int batteryVoltage = analogRead(BATTERY_PIN);
float voltage = batteryVoltage * (3.3 / 4095.0) * 2;  // Assuming voltage divider
```

### Add LED Flash Control

GPIO 4 controls the onboard LED:

```cpp
#define FLASH_LED 4
pinMode(FLASH_LED, OUTPUT);
digitalWrite(FLASH_LED, HIGH);  // Turn on
```

---

## 📊 Performance Notes

### Memory Usage
- Camera buffers: ~30-60KB depending on frame size
- HTML page: ~4KB
- Total flash usage: ~600KB
- Free heap: Typically >150KB

### Network Performance
- Camera stream: ~200-400KB/s (depends on quality settings)
- Command latency: Typically <100ms on local network
- Concurrent connections: Supports multiple viewers

### Power Consumption
- Idle: ~150mA @ 5V
- Streaming: ~300mA @ 5V
- Motors active: +500-1000mA (motor-dependent)

---

## 🚦 Future Enhancements

Ideas for Phase 2:

- [ ] PWM motor speed control
- [ ] Smooth acceleration/deceleration
- [ ] Battery voltage monitoring
- [ ] LED flashlight control
- [ ] Autonomous obstacle avoidance
- [ ] Record/playback routes
- [ ] Integration with .NET backend

---

## 📄 Code Style

- Descriptive variable names
- Comments explain hardware assumptions
- Configuration centralized in config.h
- Modular structure (separate motor control)
- Debug logging via DEBUG_PRINT macros

---

## 🔐 Pin Safety Notes

**ESP32-CAM Boot-Sensitive Pins:**
- GPIO 0: Must be LOW for flash mode
- GPIO 1/3: UART (serial)
- GPIO 12: MTDI (boot-sensitive, chosen carefully)
- Avoid: GPIO 2, 4, 16 for motor control

The chosen pins (12, 13, 14, 15) are safe for motor control and won't interfere with boot.

---

## 📞 Support

For issues:
1. Check serial output at 115200 baud
2. Verify hardware connections
3. See troubleshooting guides in docs/
4. Ensure power supply is adequate

---

**Firmware Version:** Phase 1 - Basic Camera & Motor Control
**Last Updated:** March 2026
