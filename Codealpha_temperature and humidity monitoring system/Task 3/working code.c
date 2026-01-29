#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_HX8357.h>

// ================= PIN CONFIG =================
#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST   4
#define TFT_MOSI 23
#define TFT_MISO 19
#define TFT_CLK  18

// ================= OBJECT =====================
Adafruit_HX8357 tft = Adafruit_HX8357(TFT_CS, TFT_DC, TFT_RST);

// ================= FAKE VALUES ================
float temperature = 36.5;
float humidity    = 62.0;

void setup() {
  Serial.begin(115200);

  // SPI init (important for ESP32)
  SPI.begin(TFT_CLK, TFT_MISO, TFT_MOSI);

  // TFT init
  tft.begin();
  tft.setRotation(1);   // Landscape
  tft.fillScreen(HX8357_BLACK);

  drawSensorBox();
}

void loop() {
  // Static demo (no loop updates)
}

// ================= UI =========================
void drawSensorBox() {
  int x = 40;
  int y = 80;
  int w = 240;
  int h = 100;

  // Box
  tft.fillRoundRect(x, y, w, h, 10, HX8357_GREEN);

  // Text
  tft.setTextColor(HX8357_BLACK);
  tft.setTextSize(2);
  tft.setCursor(x + 10, y + 10);
  tft.println("ENVIRONMENT");

  tft.setCursor(x + 10, y + 45);
  tft.print("Temp: ");
  tft.print(temperature);
  tft.println(" C");

  tft.setCursor(x + 10, y + 70);
  tft.print("Humidity: ");
  tft.print(humidity);
  tft.println(" %");
}
