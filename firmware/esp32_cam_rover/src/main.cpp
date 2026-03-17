#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "esp_camera.h"
#include "esp_timer.h"
#include "img_converters.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"

#include "config.h"
#include "motor_control.h"
#include "web_ui.h"

// Web server
WebServer server(SERVER_PORT);

// Camera pins for AI-Thinker ESP32-CAM
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27

#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// ====================================
// Camera Initialization
// ====================================
bool initCamera() {
    DEBUG_PRINTLN("Initializing camera...");
    
    camera_config_t config;
    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer = LEDC_TIMER_0;
    config.pin_d0 = Y2_GPIO_NUM;
    config.pin_d1 = Y3_GPIO_NUM;
    config.pin_d2 = Y4_GPIO_NUM;
    config.pin_d3 = Y5_GPIO_NUM;
    config.pin_d4 = Y6_GPIO_NUM;
    config.pin_d5 = Y7_GPIO_NUM;
    config.pin_d6 = Y8_GPIO_NUM;
    config.pin_d7 = Y9_GPIO_NUM;
    config.pin_xclk = XCLK_GPIO_NUM;
    config.pin_pclk = PCLK_GPIO_NUM;
    config.pin_vsync = VSYNC_GPIO_NUM;
    config.pin_href = HREF_GPIO_NUM;
    config.pin_sscb_sda = SIOD_GPIO_NUM;
    config.pin_sscb_scl = SIOC_GPIO_NUM;
    config.pin_pwdn = PWDN_GPIO_NUM;
    config.pin_reset = RESET_GPIO_NUM;
    config.xclk_freq_hz = 20000000;
    config.pixel_format = PIXFORMAT_JPEG;
    
    // Init with high specs to pre-allocate larger buffers
    if(psramFound()){
        config.frame_size = FRAMESIZE_UXGA;
        config.jpeg_quality = 10;
        config.fb_count = 2;
        DEBUG_PRINTLN("PSRAM found");
    } else {
        config.frame_size = FRAMESIZE_SVGA;
        config.jpeg_quality = 12;
        config.fb_count = 1;
        DEBUG_PRINTLN("PSRAM not found");
    }
    
    // Camera init
    esp_err_t err = esp_camera_init(&config);
    if (err != ESP_OK) {
        DEBUG_PRINT("Camera init failed with error 0x");
        DEBUG_PRINTLN(String(err, HEX));
        return false;
    }
    
    // Adjust settings after init
    sensor_t * s = esp_camera_sensor_get();
    if (s != NULL) {
        s->set_framesize(s, CAMERA_FRAME_SIZE);
        s->set_quality(s, CAMERA_JPEG_QUALITY);
        
        // Additional camera settings for better performance
        s->set_brightness(s, 0);     // -2 to 2
        s->set_contrast(s, 0);       // -2 to 2
        s->set_saturation(s, 0);     // -2 to 2
        s->set_special_effect(s, 0); // 0 to 6 (0 - No Effect)
        s->set_whitebal(s, 1);       // 0 = disable , 1 = enable
        s->set_awb_gain(s, 1);       // 0 = disable , 1 = enable
        s->set_wb_mode(s, 0);        // 0 to 4
        s->set_exposure_ctrl(s, 1);  // 0 = disable , 1 = enable
        s->set_aec2(s, 0);           // 0 = disable , 1 = enable
        s->set_ae_level(s, 0);       // -2 to 2
        s->set_aec_value(s, 300);    // 0 to 1200
        s->set_gain_ctrl(s, 1);      // 0 = disable , 1 = enable
        s->set_agc_gain(s, 0);       // 0 to 30
        s->set_gainceiling(s, (gainceiling_t)0);  // 0 to 6
        s->set_bpc(s, 0);            // 0 = disable , 1 = enable
        s->set_wpc(s, 1);            // 0 = disable , 1 = enable
        s->set_raw_gma(s, 1);        // 0 = disable , 1 = enable
        s->set_lenc(s, 1);           // 0 = disable , 1 = enable
        s->set_hmirror(s, 0);        // 0 = disable , 1 = enable
        s->set_vflip(s, 0);          // 0 = disable , 1 = enable
        s->set_dcw(s, 1);            // 0 = disable , 1 = enable
        s->set_colorbar(s, 0);       // 0 = disable , 1 = enable
    }
    
    DEBUG_PRINTLN("Camera initialized successfully");
    return true;
}

// ====================================
// Wi-Fi Connection
// ====================================
void initWiFi() {
    DEBUG_PRINTLN("Connecting to Wi-Fi...");
    DEBUG_PRINT("SSID: ");
    DEBUG_PRINTLN(WIFI_SSID);
    
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 30) {
        delay(500);
        DEBUG_PRINT(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        DEBUG_PRINTLN("\nWi-Fi connected!");
        DEBUG_PRINT("IP Address: ");
        DEBUG_PRINTLN(WiFi.localIP());
        DEBUG_PRINT("Signal Strength: ");
        DEBUG_PRINT(WiFi.RSSI());
        DEBUG_PRINTLN(" dBm");
    } else {
        DEBUG_PRINTLN("\nWi-Fi connection failed!");
        DEBUG_PRINTLN("Check your SSID and password in config.h");
    }
}

// ====================================
// HTTP Request Handlers
// ====================================

// Serve main control page
void handleRoot() {
    DEBUG_PRINTLN("Serving root page");
    server.send(200, "text/html", HTML_PAGE);
}

// Stream camera feed
void handleStream() {
    WiFiClient client = server.client();
    
    DEBUG_PRINTLN("Stream started");
    
    String response = "HTTP/1.1 200 OK\r\n";
    response += "Content-Type: multipart/x-mixed-replace; boundary=" STREAM_BOUNDARY "\r\n";
    response += "\r\n";
    client.print(response);
    
    while (client.connected()) {
        camera_fb_t * fb = esp_camera_fb_get();
        if (!fb) {
            DEBUG_PRINTLN("Camera capture failed");
            break;
        }
        
        client.print("--" STREAM_BOUNDARY "\r\n");
        client.print("Content-Type: image/jpeg\r\n");
        client.print("Content-Length: " + String(fb->len) + "\r\n");
        client.print("\r\n");
        client.write(fb->buf, fb->len);
        client.print("\r\n");
        
        esp_camera_fb_return(fb);
        
        if (!client.connected()) {
            break;
        }
    }
    
    DEBUG_PRINTLN("Stream ended");
}

// Movement command handlers
void handleForward() {
    moveForward();
    server.send(200, "text/plain", "OK");
}

void handleReverse() {
    moveReverse();
    server.send(200, "text/plain", "OK");
}

void handleLeft() {
    turnLeft();
    server.send(200, "text/plain", "OK");
}

void handleRight() {
    turnRight();
    server.send(200, "text/plain", "OK");
}

void handleStop() {
    stopMotors();
    server.send(200, "text/plain", "OK");
}

// 404 handler
void handleNotFound() {
    server.send(404, "text/plain", "404: Not Found");
}

// ====================================
// Setup
// ====================================
void setup() {
    // Disable brownout detector if needed (use with caution)
    #if !ENABLE_BROWNOUT_DETECTOR
    WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);
    #endif
    
    // Initialize serial
    Serial.begin(115200);
    delay(1000);
    DEBUG_PRINTLN("\n\n=================================");
    DEBUG_PRINTLN("RoverOS ESP32-CAM Starting...");
    DEBUG_PRINTLN("=================================");
    
    // Initialize motors first
    initMotors();
    
    // Initialize camera
    if (!initCamera()) {
        DEBUG_PRINTLN("FATAL: Camera initialization failed!");
        DEBUG_PRINTLN("Check camera connections and restart");
        while(1) {
            delay(1000);
        }
    }
    
    // Connect to Wi-Fi
    initWiFi();
    
    if (WiFi.status() != WL_CONNECTED) {
        DEBUG_PRINTLN("FATAL: Wi-Fi connection required!");
        DEBUG_PRINTLN("Update SSID and password in config.h");
        while(1) {
            delay(1000);
        }
    }
    
    // Setup web server routes
    server.on("/", HTTP_GET, handleRoot);
    server.on("/stream", HTTP_GET, handleStream);
    server.on("/forward", HTTP_POST, handleForward);
    server.on("/reverse", HTTP_POST, handleReverse);
    server.on("/left", HTTP_POST, handleLeft);
    server.on("/right", HTTP_POST, handleRight);
    server.on("/stop", HTTP_POST, handleStop);
    server.onNotFound(handleNotFound);
    
    // Start server
    server.begin();
    DEBUG_PRINTLN("HTTP server started");
    DEBUG_PRINTLN("=================================");
    DEBUG_PRINTLN("RoverOS Ready!");
    DEBUG_PRINT("Control Panel: http://");
    DEBUG_PRINTLN(WiFi.localIP());
    DEBUG_PRINTLN("=================================\n");
}

// ====================================
// Main Loop
// ====================================
void loop() {
    // Handle web server requests
    server.handleClient();
    
    // Small delay to prevent watchdog issues
    delay(1);
}
