
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <esp_system.h>

// ---------------- PIN CONFIGURATION ----------------

#define SDA_PIN 0
#define SCL_PIN 1
#define TOUCH_PIN 4

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// ---------------- PET SETTINGS ----------------

#define HAPPY_MS 2000
#define SLEEP_MS 60000

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// ---------------- PET VARIABLES ----------------

float eyeOpen = 1.0;
float lookX = 0;

unsigned long lastPat = 0;

bool patted = false;
bool previousTouch = false;

// ---------------- BLINK ANIMATION ----------------

void blink() {

  static unsigned long start = 0;
  static unsigned long wait = 2500;

  unsigned long now = millis();

  if (now - start > wait) {

    start = now;
    wait = random(2500, 5000);

  }

  long t = now - start;

  eyeOpen = (t < 240)
    ? abs(120 - t) / 120.0
    : 1.0;

}

// ---------------- EYE MOVEMENT ----------------

void lookAround() {

  static unsigned long start = 0;
  static unsigned long wait = 1500;

  static int target = 0;

  if (millis() - start > wait) {

    start = millis();
    wait = random(1000, 3000);

    target = 13 * random(-1, 2);

  }

  lookX += (target - lookX) * 0.4;

}

// ---------------- NORMAL FACE ----------------

void drawAwake() {

  int x = round(lookX);

  int h = max(4, (int)round(36 * eyeOpen));

  display.fillRoundRect(
    21 + x, 26 - h / 2,
    26, h, 9, SSD1306_WHITE
  );

  display.fillRoundRect(
    81 + x, 26 - h / 2,
    26, h, 9, SSD1306_WHITE
  );

  // Mouth

  display.fillRoundRect(
    58 + x * 9 / 13,
    54, 12, 4, 2,
    SSD1306_WHITE
  );

}

// ---------------- HAPPY FACE ----------------

void drawHappy() {

  int eyes[] = {34, 94};

  for (int x : eyes) {

    display.fillCircle(
      x, 31, 18, SSD1306_WHITE
    );

    display.fillCircle(
      x, 42, 17, SSD1306_BLACK
    );

  }

  // Smile

  display.fillCircle(
    64, 47, 13, SSD1306_WHITE
  );

  display.fillCircle(
    64, 40, 13, SSD1306_BLACK
  );

}

// ---------------- SLEEP FACE ----------------

void drawAsleep() {

  int eyes[] = {34, 94};

  for (int x : eyes) {

    display.fillCircle(
      x, 22, 16, SSD1306_WHITE
    );

    display.fillCircle(
      x, 14, 17, SSD1306_BLACK
    );

  }

  display.fillRoundRect(
    60, 49, 8, 6, 3,
    SSD1306_WHITE
  );

  // Sleep symbols

  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(102, 46);
  display.print("z");

  if (millis() / 600 % 2) {

    display.setTextSize(2);
    display.setCursor(112, 27);
    display.print("z");

  }

}

// ---------------- TOUCH DETECTION ----------------

void checkTouch() {

  bool currentTouch = digitalRead(TOUCH_PIN);

  // Detect a new touch instead of repeatedly
  // triggering while the sensor remains HIGH.

  if (currentTouch && !previousTouch) {

    lastPat = millis();
    patted = true;

  }

  previousTouch = currentTouch;

}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  pinMode(TOUCH_PIN, INPUT);

  randomSeed(esp_random());

  Wire.begin(SDA_PIN, SCL_PIN);

  if (!display.begin(
    SSD1306_SWITCHCAPVCC,
    0x3C,
    true,
    false
  )) {

    Serial.println("OLED initialization failed!");

    while (true) {
      delay(1000);
    }

  }

  display.setRotation(2);

  display.clearDisplay();
  display.display();

  Serial.println("Desk Pet Started!");

}

// ---------------- MAIN LOOP ----------------

void loop() {

  unsigned long now = millis();

  checkTouch();

  blink();
  lookAround();

  display.clearDisplay();

  if (patted && now - lastPat < HAPPY_MS) {

    drawHappy();

  }

  else if (now - lastPat > SLEEP_MS) {

    drawAsleep();

  }

  else {

    drawAwake();

  }

  display.display();

  delay(10);

}
