/*
Tank Shooting Game
TFT LCD ST7735S & Analog Joystick

1. Wire Connection TFT + UNO
ST7735 Pin	Arduino Pin
VCC	        5V or 3.3V
GND	        GND
CS	        D10
RST	        D9
DC (A0)	D8
SDA (MOSI)	D11
SCK	        D13
2. Wiring for Analog Joystick + Arduino Uno
Joystick Pin	Arduino Uno Pin	Function
VCC	            5V	            Power supply
GND	            GND	            Ground
VRx	            A0	            Horizontal analog input
VRy	            A1	            Vertical analog input
SW	            D2 (optional)	Button (digital read)
*/

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

// TFT pins
#define TFT_CS 10
#define TFT_RST 9
#define TFT_DC 8

// Joystick pins
#define JOY_X A0
#define JOY_Y A1
#define JOY_BTN 2

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

// Tank properties
int tankX = 60, tankY = 90;
int tankSize = 10;

// Bullet
int bulletX = -1, bulletY = -1;
bool bulletFired = false;

// Enemy
int enemyX = 20, enemyY = 20;
int enemySpeedX = 1, enemySpeedY = 1;

// Score and lives
int score = 0;
int restarts = 0;
#define MAX_RESTARTS 10

void drawTank(int x, int y, uint16_t color) {
  tft.fillRect(x, y, tankSize, tankSize, color);
}

void drawEnemy(int x, int y, uint16_t color) {
  tft.fillRect(x, y, tankSize, tankSize, color);
}

void drawBullet(int x, int y, uint16_t color) {
  tft.fillRect(x + tankSize / 2 - 1, y, 3, 5, color);
}

void resetGame() {
  tft.fillScreen(ST77XX_BLACK);
  tankX = 60; tankY = 90;
  enemyX = random(10, 100); enemyY = 10;
  bulletFired = false;
  bulletX = -1; bulletY = -1;
  score = 0;
}

void showGameOver() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_RED);
  tft.setTextSize(2);
  tft.setCursor(20, 50);
  tft.print("Game Over");
  delay(1000);
}

void setup() {
  pinMode(JOY_BTN, INPUT_PULLUP);
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);
  resetGame();
}

void loop() {
  if (restarts >= MAX_RESTARTS) {
    showGameOver();
    while (1); // Halt game
  }

  // Erase previous frames
  drawTank(tankX, tankY, ST77XX_BLACK);
  drawEnemy(enemyX, enemyY, ST77XX_BLACK);
  if (bulletFired) drawBullet(bulletX, bulletY, ST77XX_BLACK);

  // Read joystick
  int xVal = analogRead(JOY_X);
  int yVal = analogRead(JOY_Y);
  if (xVal < 400 && tankX > 0) tankX -= 2;
  if (xVal > 600 && tankX < tft.width() - tankSize) tankX += 2;
  if (yVal < 400 && tankY > 0) tankY -= 2;
  if (yVal > 600 && tankY < tft.height() - tankSize) tankY += 2;

  // Fire bullet
  if (!bulletFired && digitalRead(JOY_BTN) == LOW) {
    bulletX = tankX;
    bulletY = tankY - 5;
    bulletFired = true;
  }

  // Move bullet
  if (bulletFired) {
    bulletY -= 4;
    if (bulletY < 0) {
      bulletFired = false;
    }
  }

  // Move enemy
  enemyX += enemySpeedX;
  enemyY += enemySpeedY;

  // Bounce enemy
  if (enemyX <= 0 || enemyX >= tft.width() - tankSize) enemySpeedX *= -1;
  if (enemyY <= 0 || enemyY >= tft.height() / 2) enemySpeedY *= -1;

  // Check bullet hit
  if (bulletFired && bulletX >= enemyX && bulletX <= enemyX + tankSize &&
      bulletY >= enemyY && bulletY <= enemyY + tankSize) {
    score++;
    bulletFired = false;
    enemyX = random(10, 100);
    enemyY = 10;
  }

  // Check enemy hit player
  if (tankX < enemyX + tankSize && tankX + tankSize > enemyX &&
      tankY < enemyY + tankSize && tankY + tankSize > enemyY) {
    restarts++;
    resetGame();
    return;
  }

  // Draw everything
  drawTank(tankX, tankY, ST77XX_GREEN);
  drawEnemy(enemyX, enemyY, ST77XX_RED);
  if (bulletFired) drawBullet(bulletX, bulletY, ST77XX_WHITE);

  // Draw score
  tft.fillRect(0, 0, 60, 10, ST77XX_BLACK);
  tft.setCursor(2, 0);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.print("Score:");
  tft.print(score);

  delay(30);
}
