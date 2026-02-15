#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1351.h>
#include <VL6180X.h>

// I2C0 Sensor Pins
#define SDA_PIN 1
#define SCL_PIN 0
#define XSHUT_PIN 5

// SPI0 OLED Pins
#define SCLK_PIN 18
#define MOSI_PIN 19
#define DC_PIN   16
#define CS_PIN   17
#define RST_PIN  20

// Relay Pins
const int relayPins[] = {21, 22, 10, 14, 15};

// Initialize Display and Sensor
Adafruit_SSD1351 tft = Adafruit_SSD1351(128, 128, &SPI, CS_PIN, DC_PIN, RST_PIN);
VL6180X sensor;

void setup() {
    Serial.begin(115200);

    // SPI0 Pin Setup
    SPI.setSCK(SCLK_PIN);
    SPI.setTX(MOSI_PIN);

    // Initialize OLED
    tft.begin();
    tft.fillScreen(0x0000);
    tft.setTextColor(0xFFFF);
    tft.setTextSize(1);
    tft.setCursor(0,0);
    tft.println("BOOTING SYSTEM...");

    // Initialize Relays
    for(int i=0; i<5; i++) {
        pinMode(relayPins[i], OUTPUT);
        digitalWrite(relayPins[i], LOW);
    }

    // Initialize I2C0
    Wire.setSDA(SDA_PIN);
    Wire.setSCL(SCL_PIN);
    Wire.begin();

    // Wake and Init Sensor
    pinMode(XSHUT_PIN, OUTPUT);
    digitalWrite(XSHUT_PIN, HIGH);
    delay(50);

    if (!sensor.init()) {
        tft.setTextColor(0xF800); // Red
        tft.println("SENSOR ERROR!");
        while(1);
    }
    sensor.configureDefault();

    tft.setTextColor(0x07E0); // Green
    tft.println("SYSTEM READY");
    delay(1000);
}

void loop() {
    uint8_t range = sensor.readRangeSingleMillimeters();

    // Clear display area for live data
    tft.fillRect(0, 40, 128, 80, 0x0000);
    tft.setCursor(0, 40);
    tft.setTextColor(0xFFFF);

    // Diagnostic Output
    tft.print("Range: "); tft.print(range); tft.println("mm");

    int activeRelays = 0;
    for (int i = 0; i < 5; i++) {
        int threshold = (i + 1) * 50;
        if (range >= threshold) {
            digitalWrite(relayPins[i], HIGH);
            activeRelays++;
        } else {
            digitalWrite(relayPins[i], LOW);
        }
    }

    tft.print("Relays Active: "); tft.println(activeRelays);

    if (sensor.timeoutOccurred()) {
        tft.setTextColor(0xF800);
        tft.println("TIMEOUT DETECTED!");
    }

    delay(100);
}