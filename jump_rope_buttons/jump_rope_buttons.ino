// Reconstructed from the three code screenshots in evidence/.
// Header and pins inferred from the timer sketch and project drawing.
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_ADDR 0x3C
#define BUTTON_STARTSTOP 2
#define BUTTON_RESET 3
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

unsigned long startTime = 0;
unsigned long pausedTime = 0;
bool running = false;
bool lastStartStopState = HIGH;

bool resetPressed = false;
unsigned long resetPressStart = 0;

void setup() {
  Wire.begin();
  pinMode(BUTTON_STARTSTOP, INPUT_PULLUP);
  pinMode(BUTTON_RESET, INPUT_PULLUP);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    for (;;);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Jump Timer Ready");
  display.display();
  delay(1000);
}

void loop() {
  bool startStopState = digitalRead(BUTTON_STARTSTOP);
  // Reconstructed gap (lines 44-47). Resume from the saved time.
  if (startStopState == LOW && lastStartStopState == HIGH) {
    if (!running) {
      startTime = millis() - pausedTime;
      running = true;
    } else {
      pausedTime = millis() - startTime;
      running = false;
    }
  }
  lastStartStopState = startStopState;

  bool resetState = digitalRead(BUTTON_RESET);
  if (resetState == LOW && !resetPressed) {
    resetPressed = true;
    resetPressStart = millis();
  } else if (resetState == HIGH && resetPressed) {
    resetPressed = false;
  }

  if (resetPressed && (millis() - resetPressStart >= 2000)) {
    startTime = millis();
    pausedTime = 0;
    running = false;
    resetPressed = false;
  }

  // --- Display update ---
  display.clearDisplay();
  unsigned long elapsed = running ? (millis() - startTime) : pausedTime;

  int minutes = (elapsed / 60000);
  int seconds = (elapsed / 1000) % 60;
  int milliseconds = elapsed % 1000;

  char timeBuffer[16];
  sprintf(timeBuffer, "%02d:%02d.%03d", minutes, seconds, milliseconds);

  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print(timeBuffer);

  float calories = (elapsed / 60000.0) * 10.0;
  display.setTextSize(1);
  display.setCursor(0, 24);
  display.print("Calories: ");
  display.print(calories, 1);

  display.display();
}
