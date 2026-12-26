#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32   // your OLED size
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

unsigned long startTime = 0;

void setup() {
  Wire.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    for (;;); // hang if display not found
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Jump Timer Ready");
  display.display();
  delay(1000);

  // Start timer immediately
  startTime = millis();
}

void loop() {
  // --- Calculate elapsed time ---
  unsigned long elapsed = millis() - startTime;

  int minutes = (elapsed / 60000);
  int seconds = (elapsed / 1000) % 60;
  int milliseconds = elapsed % 1000;

  char timeBuffer[16];
  sprintf(timeBuffer, "%02d:%02d.%03d", minutes, seconds, milliseconds);

  // --- Display timer ---
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print(timeBuffer);

  // --- Calories lower down ---
  float calories = (elapsed / 60000.0) * 10.0; // 10 cal/min estimate
  display.setTextSize(1);
  display.setCursor(0, 24);
  display.print("Calories: ");
  display.print(calories, 1);

  display.display();
}