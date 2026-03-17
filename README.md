# ESP32-CAM 4WD Rover Platform

A Wi-Fi controlled 4-wheel drive rover with live camera streaming, built on the ESP32-CAM microcontroller. This project demonstrates embedded systems integration, motor control, video streaming, and web-based remote operation.

## Overview

This is a robotics platform that combines:
- Live MJPEG video streaming over Wi-Fi
- Real-time motor control through a web interface
- Tank-style differential drive for omnidirectional movement
- Embedded web server running directly on the ESP32-CAM
- Power management system supporting autonomous operation

The system is designed as a foundation for robotics experimentation and can be extended with sensors, autonomous navigation, or integration with external control systems.

## Features

- **Live Camera Streaming:** MJPEG stream accessible from any browser on the local network
- **Web-Based Control:** Responsive interface with touch and keyboard controls
- **Differential Drive:** Independent left/right motor control for forward, reverse, and turning
- **Embedded Architecture:** Self-contained system with no external server required
- **Configurable:** Adjustable camera quality, frame rate, and motor control parameters

---

## Technical Architecture

### Hardware Components

The rover is built using commonly available robotics components:

| Component | Purpose | Specifications |
|-----------|---------|----------------|
| ESP32-CAM | Main controller + camera | AI-Thinker module with OV2640 camera |
| TB6612FNG | Motor driver | Dual H-bridge, 1.2A per channel |
| MT3608 | Boost converter | Steps 3.7V battery to 5-6V for motors |
| 4x TT Motors | Drive system | Standard hobby motors in 4WD configuration |
| 3.7V Li-ion | Power source | Rechargeable battery pack |
| 4WD Chassis | Mechanical platform | Aluminum frame with independent suspension |

### System Architecture

```
┌─────────────────────────────────────────┐
│          Browser Interface               │
│    (Camera Stream + Controls)            │
└──────────────┬──────────────────────────┘
               │ HTTP/WebSocket
               │
┌──────────────▼──────────────────────────┐
│         ESP32-CAM Module                 │
│  - Camera streaming (MJPEG)              │
│  - Web server                            │
│  - Motor control logic                   │
└──────────────┬──────────────────────────┘
               │ GPIO
               │
┌──────────────▼──────────────────────────┐
│       TB6612FNG Motor Driver             │
│  - Left motor pair (Channel A)           │
│  - Right motor pair (Channel B)          │
└──────────────┬──────────────────────────┘
               │
        ┌──────┴──────┐
        ▼             ▼
    Left Motors   Right Motors
```

## Implementation Details

### Firmware Architecture

The firmware is structured into modular components:

- **main.cpp** - Core system initialization, web server, and request handling
- **motor_control** - Motor driver abstraction layer
- **config.h** - Centralized configuration for pins, Wi-Fi, and camera settings
- **web_ui** - Embedded HTML/CSS/JavaScript control interface

### Control System

Motor control uses differential drive kinematics:
- **Forward/Reverse:** Both sides drive in same direction
- **Left Turn:** Left motors reverse, right motors forward
- **Right Turn:** Right motors reverse, left motors forward  
- **Stop:** All motors off

GPIO pins were specifically selected to avoid ESP32-CAM boot conflicts (GPIO 12, 13, 14, 15).

### Camera Streaming

The camera system implements:
- OV2640 sensor configuration for optimal quality
- MJPEG compression for bandwidth efficiency
- Multi-part HTTP response for continuous streaming
- Configurable frame size (QVGA to XGA) and JPEG quality

### Power Management

The power system uses a split-rail architecture:
- Battery → MT3608 boost converter → Motor driver (5-6V)
- Battery → Voltage regulator → ESP32-CAM (5V)
- Common ground between all subsystems

This design prevents motor current draw from affecting the ESP32-CAM's operation.

---

## Software Stack

**Development Environment:**
- PlatformIO / Arduino Framework
- ESP32 Arduino Core
- ESP32 Camera Library

**Languages:**
- C++ (firmware)
- HTML/CSS/JavaScript (embedded web interface)

**Key Libraries:**
- WiFi.h - Network connectivity
- WebServer.h - HTTP server
- esp_camera.h - Camera driver interface

## API Endpoints

The embedded web server exposes a simple HTTP API:

| Endpoint | Method | Function |
|----------|--------|----------|
| `/` | GET | Serve control interface |
| `/stream` | GET | MJPEG camera stream |
| `/forward` | POST | Drive forward |
| `/reverse` | POST | Drive reverse |
| `/left` | POST | Turn left |
| `/right` | POST | Turn right |
| `/stop` | POST | Stop all motors |

## Configuration

System parameters are defined in `src/config.h`:

```cpp
// Network configuration
#define WIFI_SSID "network_name"
#define WIFI_PASSWORD "password"

// Camera settings
#define CAMERA_FRAME_SIZE FRAMESIZE_VGA     // 640x480
#define CAMERA_JPEG_QUALITY 12               // 0-63, lower is higher quality

// Motor control pins (carefully selected for ESP32-CAM compatibility)
#define MOTOR_LEFT_IN1  12
#define MOTOR_LEFT_IN2  13
#define MOTOR_RIGHT_IN1 14
#define MOTOR_RIGHT_IN2 15
```

---

## Project Structure

```
4wdHouseCar/
├── firmware/
│   └── esp32_cam_rover/
│       ├── platformio.ini          # Build configuration
│       ├── src/
│       │   ├── main.cpp            # Core firmware
│       │   ├── config.h            # System configuration
│       │   ├── motor_control.h/cpp # Motor abstraction
│       │   └── web_ui.h            # Embedded interface
│       └── README.md               # Firmware documentation
└── README.md                       # This file
```

## Pin Mapping

Motor control pins were carefully selected to avoid ESP32-CAM boot sequence conflicts:

| Function | GPIO | TB6612 Pin | Boot Safety |
|----------|------|------------|-------------|
| Left Motor IN1 | 12 | AIN1 | Safe - low at boot |
| Left Motor IN2 | 13 | AIN2 | Safe - low at boot |
| Right Motor IN1 | 14 | BIN1 | Safe - outputs PWM signal |
| Right Motor IN2 | 15 | BIN2 | Safe - outputs PWM signal |

Camera pins are hardwired on the ESP32-CAM module and documented in the main firmware file.

## Development Decisions

**Why ESP32-CAM:**
- Integrated camera module reduces component count
- Built-in Wi-Fi eliminates need for additional wireless modules
- Sufficient processing power for MJPEG streaming and motor control
- Low cost and widely available

**Why TB6612FNG over L298N:**
- Higher efficiency (less heat generation)
- Lower voltage drop
- Better suited for 3.7V battery operation
- Smaller form factor

**Why embedded web server:**
- No external server infrastructure required
- Reduces latency for control commands
- Simplifies deployment and operation
- Self-contained system

## Future Development

This platform serves as a foundation for additional robotics capabilities:

### Phase 2: Backend Integration
- ASP.NET Core Web API for centralized control
- Command logging and telemetry collection
- Multi-robot fleet management
- Real-time dashboard with SignalR

### Phase 3: Autonomous Features
- Obstacle detection using ultrasonic sensors
- Path planning algorithms
- Waypoint navigation
- Return-to-base functionality

### Phase 4: Advanced Capabilities
- SLAM (Simultaneous Localization and Mapping)
- Computer vision for object detection
- Collaborative multi-robot coordination
- Mobile app development

## Technical Challenges Addressed

**Power Management:** Motor current draw can cause voltage sag affecting the ESP32. Solution: Separate power rails with bulk capacitors and common ground.

**GPIO Compatibility:** Several ESP32 pins are boot-sensitive. Solution: Extensive testing to identify safe pins (12, 13, 14, 15) that don't interfere with startup.

**Camera Streaming Performance:** MJPEG streaming is bandwidth-intensive. Solution: Configurable quality settings and frame size to balance performance vs. quality.

**Motor Synchronization:** Mechanical differences cause drift. Solution: Tank-style differential drive compensates through independent side control.

## Performance Characteristics

- **Camera Stream:** 10-15 FPS at VGA resolution (640x480)
- **Command Latency:** <100ms on local network
- **Operating Range:** Limited by Wi-Fi coverage (~30-50 meters typical)
- **Battery Life:** ~30-45 minutes continuous operation (varies with battery capacity)
- **Concurrent Viewers:** Supports multiple simultaneous browser connections

---

## Building and Deployment

The project uses PlatformIO for build management. Firmware can be compiled and uploaded using:

```bash
cd firmware/esp32_cam_rover
pio run -t upload
```

The ESP32-CAM requires a USB-to-TTL adapter (CP2102) for programming. Serial communication runs at 115200 baud.

---

## License

This project is open source. See [LICENSE](LICENSE) for details.

## Safety Considerations

This project involves lithium batteries, motor drivers, and electronic components. Key safety considerations in the design:

- Motor power is isolated from microcontroller power rail
- Battery current flows through proper switching and regulation
- Motor driver IC has thermal protection
- GPIO pins selected to prevent boot failures
- All ground connections properly shared

When working with similar robotics projects, always verify voltage levels with a multimeter before connecting components, and never short circuit battery terminals.
