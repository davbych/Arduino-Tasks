#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#define TFT_CS 10
#define TFT_DC 9
#define TFT_RST 8

#define JOY_X A0
#define JOY_Y A1
#define BTN_RST 5
#define JOY_SW 2
#define BUZZER 4

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

#define CELL 10
#define COLS 22
#define ROWS 22
#define OFX 10
#define OFY 10

#define MAXLEN 100
uint8_t snx[MAXLEN], sny[MAXLEN]; // 0-хвост, 1-предхвостье, ..., len-1-голова
uint8_t len;
uint8_t dir; //0 - вверх, 1 - вниз, 2 - влево, 3 - вправо

uint8_t fx, fy; // food x, food y
int score;
bool gameOver;
bool started;

int8_t reqDir = -1;
uint32_t lastMove = 0;
uint32_t lastBtn = 0;
bool paused = false;
uint32_t lastJoyBtn = 0;

void resetGame();
void spawnFood();
bool isOccupied(uint8_t x, uint8_t y);
void showText(const char* msg);
void moveSnake();

void setup() {
  pinMode(BTN_RST, INPUT_PULLUP);
  pinMode(JOY_SW, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);

  tft.begin();
  tft.setSPISpeed(2000000);
  tft.setRotation(1);
  tft.fillScreen(ILI9341_BLACK);

  resetGame();
}

void resetGame() {
  len = 3;
  snx[0] = 5; sny[0] = 10; //хвост
  snx[1] = 6; sny[1] = 10; //предхвостье
  snx[2] = 7; sny[2] = 10; //голова
  dir = 3; //направление змейки
  reqDir = -1; //переменная запроса направления
  score = 0;
  gameOver = false;
  started = false;
  tft.fillScreen(ILI9341_BLACK);
  tft.drawRect(9, 9, 222, 222, ILI9341_WHITE);

  for (int i = 0; i < len; i++) tft.fillRect(OFX + snx[i] * CELL, OFY + sny[i] * CELL, CELL - 1, CELL - 1, ILI9341_GREEN);

  spawnFood();
  showText("Push joystick to START Snake.");
}

void spawnFood() {
  do {
    fx = rand() % COLS;
    fy = rand() % ROWS;
  } while (isOccupied(fx, fy));
  tft.fillRect(OFX + fx * CELL, OFY + fy * CELL, CELL - 1, CELL - 1, ILI9341_BLUE);
}

bool isOccupied(uint8_t x, uint8_t y) {
  for (int i = 0; i < len; i++)
    if (snx[i] == x && sny[i] == y) return true;
  return false;
}

void showText(const char* msg) {
  tft.fillRect(0, 232, 240, 8, ILI9341_BLACK);
  tft.setTextColor(ILI9341_CYAN);
  tft.setTextSize(1);
  tft.setCursor(0, 232);
  tft.print(msg);
}

void moveSnake() {
  if (reqDir >= 0) { //проверка на "наличие" запроса на смену направления, чтобы запретить разворот на 180 градусов
    dir = reqDir;
    reqDir = -1;
  }

  int8_t dx = 0, dy = 0; // delta x, delta y - на сколько клеток по осям сдвинется голова змейки
  if (dir == 0) dy = -1;
  else if (dir == 1) dy = 1;
  else if (dir == 2) dx = -1;
  else dx = 1;
  int hx = snx[len - 1] + dx; 
  int hy = sny[len - 1] + dy;
  if (hx < 0 || hx >= COLS || hy < 0 || hy >= ROWS || isOccupied(hx, hy)) {
    tone(BUZZER, 150, 500);
    gameOver = true;
    showText("GAME OVER! Press button on plate.");
    return;
  }

  if (hx == fx && hy == fy) { // food
    snx[len] = hx; sny[len] = hy;
    len++;
    score++;
    tone(BUZZER, 1200, 50);
    char buf[30];
    sprintf(buf, "Apples eaten: %d", score);
    showText(buf);
    spawnFood();
  } else {
    tft.fillRect(OFX + snx[0] * CELL, OFY + sny[0] * CELL, CELL - 1, CELL - 1, ILI9341_BLACK);
    for (int i = 0; i < len - 1; i++) {
      snx[i] = snx[i + 1];
      sny[i] = sny[i + 1];
    }
    snx[len - 1] = hx;
    sny[len - 1] = hy;
  }
  tft.fillRect(OFX + hx * CELL, OFY + hy * CELL, CELL - 1, CELL - 1, ILI9341_GREEN);
}

void loop() {
  if (digitalRead(BTN_RST) == LOW && millis() - lastBtn > 300) {
    lastBtn = millis();
    resetGame();
    paused = false;
    tone(BUZZER, 800, 100);
  }
  if (digitalRead(JOY_SW) == LOW && millis() - lastJoyBtn > 300) {
    lastJoyBtn = millis();
    paused = !paused;
    if (paused) {
      showText("Snake is paused!");
    } else {
      if (!started) {
        showText("Push joystick to START Snake.");
      } else {
        char buf[30];
        sprintf(buf, "Apples eaten: %d", score);
        showText(buf);
      }
    }
  }

  if (paused) return;
  if (gameOver) return;
  int vx = analogRead(JOY_X) - 512;
  int vy = analogRead(JOY_Y) - 512;
  int ax = abs(vx);
  int ay = abs(vy);
  int maxAxis = (ax > ay) ? ax : ay;

  if (maxAxis > 150) {
    if (!started) started = true;
    if (ax > ay) { //запрос на смену направления по горизонтали
      if (vx > 0 && dir != 2) reqDir = 3;
      else if (vx < 0 && dir != 3) reqDir = 2;
    } else { //запрос на смену направления по вертикали
      if (vy > 0 && dir != 0) reqDir = 1;
      else if (vy < 0 && dir != 1) reqDir = 0;
    }
  }

  if (!started) return;
  uint32_t interval = (maxAxis > 400) ? 70 : 180;
  if (millis() - lastMove >= interval) {
    lastMove = millis();
    moveSnake();
  }
}
