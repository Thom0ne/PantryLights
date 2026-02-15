#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1351.h>
#include <Adafruit_VL6180X.h>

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

// Relay Pins in order 1-5
const int relayPins[] = {21, 22, 10, 14, 15};
bool lastState[5] = {false, false, false, false, false};

Adafruit_SSD1351 tft = Adafruit_SSD1351(128, 128, &SPI, CS_PIN, DC_PIN, RST_PIN);
Adafruit_VL6180X vl = Adafruit_VL6180X();

void setup() {
    Serial.begin(115200);

    // Display Init
    SPI.setSCK(SCLK_PIN);
    SPI.setTX(MOSI_PIN);
    tft.begin();
    tft.fillScreen(0x0000);

    // Relay Init
    for(int pin : relayPins) {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, LOW);
    }

    // Sensor Init
    Wire.setSDA(SDA_PIN);
    Wire.setSCL(SCL_PIN);
    Wire.begin();

    if (!vl.begin()) {
        tft.setCursor(0, 0);
        tft.setTextColor(0xF800); // Red
        tft.println("SENSOR ERROR");
        while (1);
    }
}

void loop() {
    uint8_t range = vl.readRange();

    // Display Refresh
    tft.fillRect(0, 0, 128, 30, 0x0000); // Clear top
    tft.setCursor(0, 5);
    tft.setTextColor(0xFFFF);
    tft.setTextSize(2);
    tft.print("D: "); tft.print(range); tft.println("mm");
    tft.setTextSize(1);

    // Relay Logic based on your requirements
    for (int i = 0; i < 5; i++) {
        int threshold = (i + 1) * 50;
        bool currentState = (range >= threshold);

        if (currentState != lastState[i]) {
            // State changed! Flash Troubleshooting Message
            tft.fillRect(0, 40, 128, 20, 0x0000); // Clear flash area
            tft.setCursor(10, 45);

            if (currentState) {
                tft.setTextColor(0x07E0); // Green
                tft.print("R"); tft.print(i+1); tft.println("-ON ");
                digitalWrite(relayPins[i], HIGH);
            } else {
                tft.setTextColor(0xF800); // Red
                tft.print("R"); tft.print(i+1); tft.println("-OFF");
                digitalWrite(relayPins[i], LOW);
            }
            lastState[i] = currentState;
            delay(500); // Visual hold for the flash message
        }
    }

    // Diagnostic Visual: Show a row of boxes representing relay states
    for (int j = 0; j < 5; j++) {
        uint16_t color = lastState[j] ? 0x07E0 : 0x3186; // Green vs Dark Grey
        tft.fillRect(10 + (j * 22), 80, 15, 15, color);
    }

    delay(50);
}
