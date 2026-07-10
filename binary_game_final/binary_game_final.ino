#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire);

const int startButtonPin = 15;
const int checkButtonPin = 27;
const int endButtonPin   = 4;
const int dipPins[4] = {26, 25, 33, 32};

int nums[8];
bool isWrong[8];
int currentIndex = 0;
int correctCount = 0;

/* ================= HELPER: DRAW CROSS ================= */
void drawCrossOnNumber(int x, int y, int num) {
  int16_t bx, by;
  uint16_t bw, bh;
  display.getTextBounds(String(num), x, y, &bx, &by, &bw, &bh);

  display.drawLine(bx, by, bx + bw, by + bh, SH110X_WHITE);
  display.drawLine(bx, by + bh, bx + bw, by, SH110X_WHITE);
}
/* ===================================================== */

void setup() {
  Serial.begin(115200);

  pinMode(startButtonPin, INPUT_PULLUP);
  pinMode(checkButtonPin, INPUT_PULLUP);
  pinMode(endButtonPin, INPUT_PULLUP);

  for (int i = 0; i < 4; i++) {
    pinMode(dipPins[i], INPUT_PULLDOWN);
  }

  randomSeed(esp_random());

  if (!display.begin(0x3C, true)) {
    for (;;);
  }

  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(2);
  display.setCursor(0,0);
  display.println("   BINARY   ");
  display.println("    GAME    ");
  display.display();
  delay(2000);

  showStartScreen();
}

void loop() {

  /* ================= START ================= */
  if (digitalRead(startButtonPin) == LOW) {
    delay(50);
    if (digitalRead(startButtonPin) == LOW) {

      for (int i = 0; i < 8; i++) {
        nums[i] = random(0, 16);
        isWrong[i] = false;
      }

      display.clearDisplay();
      display.setTextSize(2);

      String row1 = "", row2 = "";
      for (int i = 0; i < 4; i++) row1 += String(nums[i]) + " ";
      for (int i = 4; i < 8; i++) row2 += String(nums[i]) + " ";

      int16_t x1, y1;
      uint16_t w, h;

      display.getTextBounds(row1, 0, 0, &x1, &y1, &w, &h);
      display.setCursor((SCREEN_WIDTH - w) / 2, 10);
      display.print(row1);

      display.getTextBounds(row2, 0, 0, &x1, &y1, &w, &h);
      display.setCursor((SCREEN_WIDTH - w) / 2, 40);
      display.print(row2);

      display.display();
      delay(5000);

      display.clearDisplay();
      display.display();

      currentIndex = 0;
      correctCount = 0;

      while (digitalRead(startButtonPin) == LOW) delay(10);
    }
  }

  /* ================= CHECK ================= */
  if (currentIndex < 8 && digitalRead(checkButtonPin) == LOW) {
    delay(50);
    if (digitalRead(checkButtonPin) == LOW) {

      int userVal = readDipValue();
      display.clearDisplay();
      display.setTextSize(2);

      if (userVal == nums[currentIndex]) {
        display.setCursor(20, 30);
        display.print("Correct");
        correctCount++;
      } else {
        display.setCursor(20, 30);
        display.print("Wrong");
        isWrong[currentIndex] = true;
      }

      display.display();
      delay(2000);

      display.clearDisplay();
      display.display();

      currentIndex++;
      if (currentIndex == 8) showScore();

      while (digitalRead(checkButtonPin) == LOW) delay(10);
    }
  }

  /* ================= END ================= */
  if (digitalRead(endButtonPin) == LOW) {
    delay(50);
    if (digitalRead(endButtonPin) == LOW) {
      showScore();
      while (digitalRead(endButtonPin) == LOW) delay(10);
    }
  }
}

/* ================= HELPERS ================= */

int readDipValue() {
  int val = 0;
  for (int i = 0; i < 4; i++) {
    val |= (digitalRead(dipPins[i]) << i);
  }
  return val;
}

void showScore() {
  // 1. SHOW SCORE TEXT
  display.clearDisplay();
  display.setTextSize(2); // Normal/Medium Size
  
  String scoreText = "SCORE:" + String(correctCount) + "/8";
  
  // Center the text
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(scoreText, 0, 0, &x1, &y1, &w, &h);
  
  display.setCursor((SCREEN_WIDTH - w) / 2, (SCREEN_HEIGHT - h) / 2);
  display.print(scoreText);
  display.display();
  
  delay(2000); // Wait 2 seconds

  // 2. SHOW NUMBER PATTERN
  display.clearDisplay();
  display.setTextSize(2); 

  int xStart = 10;
  int yRow1 = 10; 
  int yRow2 = 40;
  int spacing = 28;

  // Row 1
  for (int i = 0; i < 4; i++) {
    int x = xStart + i * spacing;
    display.setCursor(x, yRow1);
    display.print(nums[i]);

    if (isWrong[i]) {
      drawCrossOnNumber(x, yRow1, nums[i]);
    }
  }

  // Row 2
  for (int i = 4; i < 8; i++) {
    int x = xStart + (i - 4) * spacing;
    display.setCursor(x, yRow2);
    display.print(nums[i]);

    if (isWrong[i]) {
      drawCrossOnNumber(x, yRow2, nums[i]);
    }
  }

  display.display();
  delay(5000); // Show pattern for 5 seconds

  showStartScreen();
  currentIndex = 8;
}

void showStartScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0,0);
  display.println("Press START...");
  display.display();
}