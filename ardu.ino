#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET 4
#define OLED_ADDRESS 0x3C
#define TCA_BASE_ADDRESS 0x70

const uint8_t NUM_MULTIPLEXERS = 8;
const uint8_t NUM_CHANNELS = 8;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void selectMuxChannel(uint8_t muxIndex, uint8_t channel) {
  Wire.beginTransmission(TCA_BASE_ADDRESS + muxIndex);
  Wire.write(1 << channel);
  Wire.endTransmission();
}

bool initDisplay(uint8_t muxIndex, uint8_t channel) {
  selectMuxChannel(muxIndex, channel);
  
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.print(F("Ekran nie startuje: "));
    Serial.print(muxIndex);
    Serial.print(F("-"));
    Serial.println(channel);
    return false;
  }
  
  display.clearDisplay();
  display.display();
  
  Serial.print(F("Odpalony ekran: "));
  Serial.print(muxIndex);
  Serial.print(F("-"));
  Serial.println(channel);
  
  return true;
}

void showScreenInfo(uint8_t muxIndex, uint8_t channel) {
  selectMuxChannel(muxIndex, channel);
  
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  
  display.setTextSize(2);
  display.setCursor(10, 0);
  display.print(F("EKRAN:"));
  ^
  display.setTextSize(5);
  display.setCursor(10, 20);
  display.print(muxIndex);
  display.setCursor(50, 20);
  display.print(F("-"));
  display.setCursor(90, 20);
  display.print(channel);
  
  display.display();
  
  Serial.print(F("Wyswietlam ekran: "));
  Serial.print(muxIndex);
  Serial.print(F("-"));
  Serial.println(channel);
}

void setup() {
  Serial.begin(9600);
  while (!Serial && millis() < 3000);
  
  Serial.println(F("odpalam system TCA9548A..."));
  
  Wire.begin();
  Wire.setClock(400000);
  
  uint8_t successCount = 0;
  for (uint8_t mux = 0; mux < NUM_MULTIPLEXERS; mux++) {
    for (uint8_t ch = 0; ch < NUM_CHANNELS; ch++) {
      if (initDisplay(mux, ch)) {
        successCount++;
      }
      delay(50);
    }
  }
  
  Serial.print(F("Odpalone: "));
  Serial.print(successCount);
  Serial.print(F(" z "));
  Serial.print(NUM_MULTIPLEXERS * NUM_CHANNELS);
  Serial.println(F(" ekranow"));
  
  delay(1000);
}

void loop() {
  for (uint8_t mux = 0; mux < NUM_MULTIPLEXERS; mux++) {
    for (uint8_t ch = 0; ch < NUM_CHANNELS; ch++) {
      showScreenInfo(mux, ch);
      delay(100);
    }
  }
}
