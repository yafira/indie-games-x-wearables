/*
  Cute Wearable Pin: WIGNYC Wearable Workshop (pastel goth edition)
  Board: LilyGo T-Display S3
  Library needed: LovyanGFX (install from Arduino Library Manager)

  THREE MODES:
    1) Kitty pet   : right button = pet the black kitty (hearts!)
    2) Jump game   : right button = jump. Hop over mushrooms and crystals,
                     and grab the golden stars for bonus points!
    3) Player 1    : right button = change the sky (dusk colors)

  LEFT button (BOOT, GPIO0) = next mode
  RIGHT button (GPIO14)     = action

  EDIT THIS LINE to put a name on the title screen:
*/
const char* PLAYER_NAME = "PLAYER 1";

// Arduino IDE settings:
//   Board: ESP32S3 Dev Module
//   USB CDC On Boot: Enabled
//   Flash Size: 16MB, PSRAM: OPI PSRAM
//   (if upload fails: hold BOOT, plug in USB, release BOOT)

#define LGFX_USE_V1
#include <LovyanGFX.hpp>

#define PIN_POWER_ON 15
#define PIN_BTN_MODE 0
#define PIN_BTN_ACTION 14

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_Parallel8 _bus;
  lgfx::Light_PWM _light;
public:
  LGFX() {
    {
      auto cfg = _bus.config();
      cfg.freq_write = 20000000;
      cfg.pin_wr = 8; cfg.pin_rd = 9; cfg.pin_rs = 7;
      cfg.pin_d0 = 39; cfg.pin_d1 = 40; cfg.pin_d2 = 41; cfg.pin_d3 = 42;
      cfg.pin_d4 = 45; cfg.pin_d5 = 46; cfg.pin_d6 = 47; cfg.pin_d7 = 48;
      _bus.config(cfg);
      _panel.setBus(&_bus);
    }
    {
      auto cfg = _panel.config();
      cfg.pin_cs = 6; cfg.pin_rst = 5; cfg.pin_busy = -1;
      cfg.memory_width = 240; cfg.memory_height = 320;
      cfg.panel_width = 170;  cfg.panel_height = 320;
      cfg.offset_x = 35; cfg.offset_y = 0;
      cfg.readable = false; cfg.invert = true; cfg.rgb_order = false;
      cfg.dlen_16bit = false; cfg.bus_shared = false;
      _panel.config(cfg);
    }
    {
      auto cfg = _light.config();
      cfg.pin_bl = 38; cfg.invert = false; cfg.freq = 44100; cfg.pwm_channel = 7;
      _light.config(cfg);
      _panel.setLight(&_light);
    }
    setPanel(&_panel);
  }
};

LGFX tft;
LGFX_Sprite canvas(&tft);   // we draw everything here, then show it (no flicker)

// ---------- lavender dusk themes (red, green, blue) ----------
// The sky fades from "top" to "mid" to "hor" (the horizon glow).
struct Theme { uint8_t top[3], mid[3], hor[3], accent[3], ground[3], deco[3]; };
Theme themes[4] = {
  // lavender dusk
  {{ 62,  46, 112}, {150, 118, 208}, {255, 200, 222}, {255, 196, 222}, { 64,  48, 102}, { 96,  72, 150}},
  // twilight
  {{ 40,  32,  88}, {110,  90, 180}, {235, 185, 225}, {198, 176, 255}, { 48,  38,  92}, { 72,  58, 130}},
  // midnight
  {{ 24,  20,  60}, { 70,  56, 130}, {160, 130, 210}, {206, 186, 255}, { 34,  28,  70}, { 50,  42, 100}},
  // rose sunset
  {{ 88,  60, 130}, {190, 130, 200}, {255, 214, 200}, {255, 206, 222}, { 80,  56, 110}, {120,  84, 150}}
};
int themeIdx = 0;

uint16_t C(const uint8_t* c) { return canvas.color565(c[0], c[1], c[2]); }
uint16_t ACCENT() { return C(themes[themeIdx].accent); }
uint16_t GROUND() { return C(themes[themeIdx].ground); }
uint16_t DECO()   { return C(themes[themeIdx].deco); }
uint16_t WHITE()  { return canvas.color565(255, 255, 255); }
uint16_t TEXT()   { return canvas.color565(255, 240, 250); }
uint16_t SHADOW() { return canvas.color565(28, 20, 52); }
uint16_t PINK()   { return canvas.color565(255, 198, 222); }   // pastel pink
uint16_t GOLD()   { return canvas.color565(255, 216, 130); }
uint16_t CRYSTAL(){ return canvas.color565(196, 168, 255); }
uint16_t CLOUD()  { return canvas.color565(190, 162, 228); }

// black cat colors
uint16_t FUR()       { return canvas.color565(22, 20, 30); }
uint16_t FUR_MARK()  { return canvas.color565(70, 64, 94); }
uint16_t FUR_LIGHT() { return canvas.color565(46, 42, 62); }
uint16_t OUTLINE()   { return canvas.color565(150, 132, 196); }   // soft purple rim light
uint16_t EYE_GLOW()  { return canvas.color565(214, 190, 255); }

int wrapX(int v, int range) {       // keeps scrolling things looping around
  int r = v % range;
  if (r < 0) r += range;
  return r;
}

uint8_t lerp8(uint8_t a, uint8_t b, float t) { return (uint8_t)(a + (b - a) * t); }

// Paints the sky: dark violet at the top, lavender in the middle, pastel pink glow at the horizon
void drawSkyGradient(int h) {
  const Theme &t = themes[themeIdx];
  for (int y = 0; y < h; y += 3) {
    float f = (float)y / h;
    uint8_t r, g, b;
    if (f < 0.5f) {
      float k = f * 2;
      r = lerp8(t.top[0], t.mid[0], k); g = lerp8(t.top[1], t.mid[1], k); b = lerp8(t.top[2], t.mid[2], k);
    } else {
      float k = (f - 0.5f) * 2;
      r = lerp8(t.mid[0], t.hor[0], k); g = lerp8(t.mid[1], t.hor[1], k); b = lerp8(t.mid[2], t.hor[2], k);
    }
    canvas.fillRect(0, y, 320, 3, canvas.color565(r, g, b));
  }
}

// ---------- drawing helpers ----------
void drawHeart(int x, int y, int r, uint16_t col) {
  canvas.fillCircle(x - r / 2, y, r * 55 / 100, col);
  canvas.fillCircle(x + r / 2, y, r * 55 / 100, col);
  canvas.fillTriangle(x - r, y + r / 4, x + r, y + r / 4, x, y + r + r / 3, col);
}

void drawSparkle(int x, int y, int r, uint16_t col) {
  canvas.fillTriangle(x, y - r, x - r / 4, y, x + r / 4, y, col);
  canvas.fillTriangle(x, y + r, x - r / 4, y, x + r / 4, y, col);
  canvas.fillTriangle(x - r, y, x, y - r / 4, x, y + r / 4, col);
  canvas.fillTriangle(x + r, y, x, y - r / 4, x, y + r / 4, col);
}

void drawFlower(int x, int y) {
  canvas.fillCircle(x - 3, y, 2, WHITE());
  canvas.fillCircle(x + 3, y, 2, WHITE());
  canvas.fillCircle(x, y - 3, 2, WHITE());
  canvas.fillCircle(x, y + 3, 2, WHITE());
  canvas.fillCircle(x, y, 2, PINK());
}

void drawMushroom(int x, int gy) {      // gy = ground line
  canvas.fillRect(x + 7, gy - 10, 9, 10, canvas.color565(245, 238, 255));
  canvas.fillEllipse(x + 11, gy - 14, 13, 10, PINK());
  canvas.fillCircle(x + 6, gy - 16, 2, WHITE());
  canvas.fillCircle(x + 14, gy - 18, 2, WHITE());
  canvas.fillCircle(x + 17, gy - 13, 2, WHITE());
}

void drawCrystal(int x, int gy) {
  canvas.fillTriangle(x + 11, gy - 32, x + 2, gy - 14, x + 20, gy - 14, CRYSTAL());
  canvas.fillTriangle(x + 2, gy - 14, x + 20, gy - 14, x + 11, gy, CRYSTAL());
  canvas.fillTriangle(x + 8, gy - 22, x + 11, gy - 29, x + 11, gy - 15, WHITE());
}

// A crescent moon (drawn row by row so the sky shows through the bite)
void drawMoon(int mx, int my) {
  uint16_t halo = canvas.color565(190, 165, 230);
  canvas.drawCircle(mx, my, 20, halo);
  uint16_t moonCol = canvas.color565(255, 246, 205);
  int bx = mx + 7, by = my - 4;              // the "bite" circle
  for (int dy = -15; dy <= 15; dy++) {
    int w1 = (int)sqrt(15.0 * 15.0 - dy * dy);
    int x1 = mx - w1, x2 = mx + w1;
    int dy2 = dy + 4;                          // row relative to the bite center
    if (abs(dy2) <= 13) {
      int w2 = (int)sqrt(13.0 * 13.0 - dy2 * dy2);
      int leftEnd = min(x2, bx - w2 - 1);
      if (leftEnd >= x1) canvas.drawFastHLine(x1, my + dy, leftEnd - x1 + 1, moonCol);
      int rightStart = max(x1, bx + w2 + 1);
      if (rightStart <= x2) canvas.drawFastHLine(rightStart, my + dy, x2 - rightStart + 1, moonCol);
    } else {
      canvas.drawFastHLine(x1, my + dy, x2 - x1 + 1, moonCol);
    }
  }
}

// Moon and twinkling stars in the sky
void drawSky(unsigned long t) {
  const int sx[] = {120, 175, 215, 300, 150, 280,  98,  50};
  const int sy[] = { 22,  18,  24,  70,  10,  50,  70,  80};
  for (int i = 0; i < 8; i++) {
    int r = 2 + (int)(2 * (sin(t / 400.0 + i * 1.7) + 1));
    drawSparkle(sx[i], sy[i], r, WHITE());
  }
  drawMoon(240, 38);
}

// Black kitty. cx,cy = center of head. sc = size (1.0 big, 0.5 small).
// withBody = true adds body, paws and a swishy tail (used in the game).
void drawKitty(int cx, int cy, float sc, bool happy, bool blink, bool withBody, float tailPhase) {
  auto S = [&](float v) { return (int)(v * sc); };
  uint16_t pinkIn = canvas.color565(206, 150, 184);   // dusty pastel pink inside the ears

  if (withBody) {
    for (int k = 0; k < 7; k++) {                                   // tail
      int tx = cx - S(34) - k * S(4);
      int ty = cy + S(38) - k * S(7) + (int)(sin(tailPhase + k * 0.5f) * S(3));
      canvas.fillCircle(tx, ty, max(2, S(5)) + 1, OUTLINE());
      canvas.fillCircle(tx, ty, max(2, S(5)), FUR());
    }
    canvas.fillEllipse(cx, cy + S(40), S(32), S(22), FUR());        // body
    canvas.drawEllipse(cx, cy + S(40), S(32), S(22), OUTLINE());
    canvas.fillEllipse(cx, cy + S(46), S(18), S(13), FUR_LIGHT());  // belly
    canvas.fillEllipse(cx - S(16), cy + S(58), S(11), S(6), FUR_LIGHT());  // paws
    canvas.fillEllipse(cx + S(16), cy + S(58), S(11), S(6), FUR_LIGHT());
  }

  // ears
  canvas.fillTriangle(cx - S(38), cy - S(14), cx - S(34), cy - S(52), cx - S(8), cy - S(28), FUR());
  canvas.fillTriangle(cx + S(38), cy - S(14), cx + S(34), cy - S(52), cx + S(8), cy - S(28), FUR());
  canvas.drawTriangle(cx - S(38), cy - S(14), cx - S(34), cy - S(52), cx - S(8), cy - S(28), OUTLINE());
  canvas.drawTriangle(cx + S(38), cy - S(14), cx + S(34), cy - S(52), cx + S(8), cy - S(28), OUTLINE());
  canvas.fillTriangle(cx - S(32), cy - S(24), cx - S(30), cy - S(42), cx - S(16), cy - S(28), pinkIn);
  canvas.fillTriangle(cx + S(32), cy - S(24), cx + S(30), cy - S(42), cx + S(16), cy - S(28), pinkIn);
  // head
  canvas.fillEllipse(cx, cy, S(44), S(34), FUR());
  canvas.drawEllipse(cx, cy, S(44), S(34), OUTLINE());
  // soft forehead marks
  canvas.drawLine(cx, cy - S(33), cx, cy - S(22), FUR_MARK());
  canvas.drawLine(cx - S(9), cy - S(31), cx - S(7), cy - S(22), FUR_MARK());
  canvas.drawLine(cx + S(9), cy - S(31), cx + S(7), cy - S(22), FUR_MARK());
  // muzzle
  canvas.fillEllipse(cx, cy + S(13), S(18), S(12), FUR_LIGHT());
  // glowing eyes
  if (happy) {  // ^ ^
    canvas.drawLine(cx - S(26), cy + S(2), cx - S(19), cy - S(6), EYE_GLOW());
    canvas.drawLine(cx - S(19), cy - S(6), cx - S(12), cy + S(2), EYE_GLOW());
    canvas.drawLine(cx + S(12), cy + S(2), cx + S(19), cy - S(6), EYE_GLOW());
    canvas.drawLine(cx + S(19), cy - S(6), cx + S(26), cy + S(2), EYE_GLOW());
  } else if (blink) {  // - -
    canvas.drawFastHLine(cx - S(26), cy - S(2), S(14), EYE_GLOW());
    canvas.drawFastHLine(cx + S(12), cy - S(2), S(14), EYE_GLOW());
  } else {
    canvas.fillCircle(cx - S(19), cy - S(2), max(2, S(7)), EYE_GLOW());
    canvas.fillCircle(cx + S(19), cy - S(2), max(2, S(7)), EYE_GLOW());
    canvas.fillEllipse(cx - S(19), cy - S(2), max(1, S(2)), max(2, S(6)), FUR());   // slit pupils
    canvas.fillEllipse(cx + S(19), cy - S(2), max(1, S(2)), max(2, S(6)), FUR());
    canvas.fillCircle(cx - S(22), cy - S(5), max(1, S(2)), WHITE());
    canvas.fillCircle(cx + S(16), cy - S(5), max(1, S(2)), WHITE());
  }
  // nose + mouth
  canvas.fillTriangle(cx - S(3), cy + S(5), cx + S(3), cy + S(5), cx, cy + S(9), PINK());
  canvas.drawLine(cx, cy + S(9), cx - S(5), cy + S(14), OUTLINE());
  canvas.drawLine(cx, cy + S(9), cx + S(5), cy + S(14), OUTLINE());
  // blush (soft and dusty)
  uint16_t blush = canvas.color565(120, 78, 112);
  canvas.fillEllipse(cx - S(32), cy + S(9), S(8), S(5), blush);
  canvas.fillEllipse(cx + S(32), cy + S(9), S(8), S(5), blush);
  // whiskers
  uint16_t whisk = canvas.color565(200, 186, 235);
  canvas.drawLine(cx - S(46), cy + S(2), cx - S(58), cy - S(1), whisk);
  canvas.drawLine(cx - S(46), cy + S(10), cx - S(58), cy + S(13), whisk);
  canvas.drawLine(cx + S(46), cy + S(2), cx + S(58), cy - S(1), whisk);
  canvas.drawLine(cx + S(46), cy + S(10), cx + S(58), cy + S(13), whisk);
  // pastel pink bow
  int bx = cx + S(30), by = cy - S(34);
  canvas.fillTriangle(bx, by, bx - S(14), by - S(9), bx - S(14), by + S(9), PINK());
  canvas.fillTriangle(bx, by, bx + S(14), by - S(9), bx + S(14), by + S(9), PINK());
  canvas.fillCircle(bx, by, max(2, S(5)), WHITE());
}

void drawModeDots() {
  extern int mode;
  for (int i = 0; i < 3; i++) {
    uint16_t col = (i == mode) ? ACCENT() : canvas.color565(120, 100, 160);
    canvas.fillCircle(290 + i * 11, 10, 4, col);
  }
}

// ---------- state ----------
int mode = 0;
const int NUM_MODES = 3;

// Mode 1: pet
struct Heart { float x, y, vy; int life; };
Heart hearts[10];
unsigned long happyUntil = 0, nextBlink = 2000, blinkEnd = 0;

void spawnHearts() {
  for (auto &h : hearts) {
    h.x = 160 + random(-60, 60); h.y = 70 + random(0, 20);
    h.vy = -(1.0f + random(0, 15) / 10.0f); h.life = 30 + random(0, 25);
  }
  happyUntil = millis() + 1800;
}

void runPet() {
  unsigned long now = millis();
  if (now > nextBlink) { blinkEnd = now + 160; nextBlink = now + 2500 + random(0, 2500); }
  bool blink = now < blinkEnd;
  bool happy = now < happyUntil;
  int bounce = (int)(sin(now / 250.0f) * (happy ? 7 : 2));

  drawSkyGradient(150);
  drawSky(now);
  canvas.fillRect(0, 150, 320, 20, GROUND());
  canvas.drawFastHLine(0, 150, 320, ACCENT());
  drawMushroom(34, 150);
  drawMushroom(262, 150);
  drawFlower(88, 160);
  drawFlower(232, 162);
  canvas.fillEllipse(160, 152, 62, 5, SHADOW());          // little shadow
  drawKitty(160, 95 + bounce, 1.0f, happy, blink, false, 0);

  for (auto &h : hearts) {
    if (h.life > 0) {
      drawHeart((int)h.x, (int)h.y, 8, ACCENT());
      h.y += h.vy; h.life--;
    }
  }
  canvas.setFont(&fonts::Font2);
  canvas.setTextColor(TEXT(), GROUND());
  canvas.setTextDatum(bottom_center);
  canvas.drawString("press right to pet me!", 160, 169);
}

// Mode 2: jump game
const int GROUND_Y = 140;
float jy = 0, jvy = 0;
struct Obst { float x; bool on; int type; };   // type 0 = mushroom, 1 = crystal
Obst obst[3];
struct Bonus { float x; int h; bool on; };     // a golden star floating above the ground
Bonus bonus;
int bonusScore = 0;
int popFrames = 0, popX = 0, popY = 0;          // little "+5" text
float speed = 4;
float groundScroll = 0;
unsigned long score = 0;
unsigned long bestScore = 0;
bool gameOver = false;
unsigned long frames = 0;

void resetGame() {
  jy = 0; jvy = 0; speed = 4; score = 0; frames = 0; gameOver = false;
  groundScroll = 0; bonusScore = 0; popFrames = 0;
  for (auto &o : obst) o.on = false;
  bonus.on = false;
}

void runGame(bool actionPressed) {
  if (actionPressed) {
    if (gameOver) resetGame();
    else if (jy == 0) jvy = 9.5f;   // jump!
  }
  if (!gameOver) {
    frames++;
    speed = 4 + score / 120.0f;
    if (speed > 8) speed = 8;
    groundScroll += speed;
    jvy -= 0.75f; jy += jvy;
    if (jy <= 0) { jy = 0; jvy = 0; }

    // spawn mushrooms and crystals with space between them
    float farthest = 0;
    for (auto &o : obst) if (o.on && o.x > farthest) farthest = o.x;
    if (farthest < 320 - (150 + random(0, 120))) {
      for (auto &o : obst) if (!o.on) {
        o.on = true; o.x = 330; o.type = (random(0, 10) < 6) ? 0 : 1;
        break;
      }
    }
    for (auto &o : obst) {
      if (!o.on) continue;
      o.x -= speed;
      if (o.x < -30) o.on = false;
      int oh = (o.type == 0) ? 24 : 32;               // how tall it is
      bool hitX = (o.x + 22 > 54) && (o.x + 2 < 82);   // lines up with the kitty
      bool hitY = (jy < oh - 4);                       // kitty is too low to clear it
      if (hitX && hitY) {
        gameOver = true;
        if (score > bestScore) bestScore = score;
      }
    }

    // golden star: spawn, move, collect
    if (!bonus.on && frames > 60 && random(0, 100) < 2) {
      bonus.on = true; bonus.x = 330; bonus.h = random(78, 102);
    }
    if (bonus.on) {
      bonus.x -= speed;
      if (bonus.x < -20) bonus.on = false;
      if (bonus.x > 48 && bonus.x < 90 && (jy + 58 > bonus.h - 8) && (jy < bonus.h + 8)) {
        bonus.on = false;
        bonusScore += 5;
        popFrames = 20; popX = (int)bonus.x; popY = GROUND_Y - bonus.h;
      }
    }
    score = frames / 6 + bonusScore;
  }

  // ---- draw the scene ----
  drawSkyGradient(GROUND_Y);
  drawSky(millis());
  for (int i = 0; i < 4; i++) {                       // dark hills far away
    int hx = wrapX(i * 150 - (int)(frames * 0.6f), 600) - 100;
    canvas.fillEllipse(hx, GROUND_Y, 90, 36, DECO());
  }
  canvas.fillEllipse(wrapX(300 - (int)(frames / 2), 420) - 60, 78, 22, 8, CLOUD());   // clouds
  canvas.fillEllipse(wrapX(300 - (int)(frames / 2), 420) - 40, 84, 16, 7, CLOUD());
  canvas.fillEllipse(wrapX(120 - (int)(frames / 3), 420) - 60, 62, 18, 7, CLOUD());

  canvas.fillRect(0, GROUND_Y, 320, 30, GROUND());
  canvas.drawFastHLine(0, GROUND_Y, 320, ACCENT());
  for (int i = 0; i < 6; i++) {                       // flowers scroll with the ground
    int fx = wrapX(i * 70 - (int)groundScroll, 420) - 20;
    drawFlower(fx, GROUND_Y + 12 + (i % 2) * 11);
  }

  for (auto &o : obst) {
    if (!o.on) continue;
    if (o.type == 0) drawMushroom((int)o.x, GROUND_Y);
    else drawCrystal((int)o.x, GROUND_Y);
  }
  if (bonus.on) {                                      // golden star
    int sy = GROUND_Y - bonus.h;
    int pulse = (int)(2 * sin(millis() / 150.0));
    drawSparkle((int)bonus.x, sy, 11 + pulse, GOLD());
    canvas.fillCircle((int)bonus.x, sy, 3, WHITE());
  }

  // kitty (head center sits 32 px above her feet at this size)
  drawKitty(68, GROUND_Y - 32 - (int)jy, 0.5f, gameOver ? false : (jy > 0), false, true, frames * 0.4f);

  if (popFrames > 0) {
    canvas.setFont(&fonts::Font2);
    canvas.setTextColor(GOLD());
    canvas.setTextDatum(middle_center);
    canvas.drawString("+5", popX, popY - (20 - popFrames));
    popFrames--;
  }

  canvas.setFont(&fonts::Font2);
  canvas.setTextColor(TEXT());
  canvas.setTextDatum(top_left);
  canvas.drawString(String("score ") + score, 8, 6);
  canvas.drawString(String("best ") + bestScore, 8, 24);

  if (gameOver) {
    canvas.setFont(&fonts::FreeSansBold18pt7b);
    canvas.setTextDatum(middle_center);
    canvas.setTextColor(SHADOW());
    canvas.drawString("oops!", 162, 64);
    canvas.setTextColor(PINK());
    canvas.drawString("oops!", 160, 62);
    canvas.setFont(&fonts::Font2);
    canvas.setTextColor(TEXT());
    canvas.drawString("press right to try again", 160, 95);
  }
}

// Mode 3: title screen
void runTitle() {
  unsigned long now = millis();
  drawSkyGradient(170);
  drawMoon(272, 40);
  // sparkles around the edges
  for (int i = 0; i < 9; i++) {
    int x = 20 + (i * 37) % 230;
    int y = 15 + (i * 53) % 140;
    int r = 4 + (int)(4 + 4 * sin(now / 300.0f + i * 1.7f));
    drawSparkle(x, y, r, (i % 2) ? WHITE() : ACCENT());
  }
  canvas.setFont(&fonts::FreeSansBold24pt7b);
  canvas.setTextDatum(middle_center);
  canvas.setTextColor(SHADOW());
  canvas.drawString(PLAYER_NAME, 163, 73);   // soft shadow
  canvas.setTextColor(ACCENT());
  canvas.drawString(PLAYER_NAME, 160, 70);

  if ((now / 600) % 2 == 0) {
    canvas.setFont(&fonts::FreeSansBold12pt7b);
    canvas.setTextColor(TEXT());
    canvas.drawString("PRESS START", 160, 125);
  }
  drawHeart(40, 148, 10, ACCENT());
  drawHeart(280, 148, 10, ACCENT());
}

// ---------- main ----------
bool lastMode = HIGH, lastAction = HIGH;
unsigned long lastFrame = 0;

void setup() {
  pinMode(PIN_POWER_ON, OUTPUT);
  digitalWrite(PIN_POWER_ON, HIGH);
  pinMode(PIN_BTN_MODE, INPUT_PULLUP);
  pinMode(PIN_BTN_ACTION, INPUT_PULLUP);

  tft.init();
  tft.setRotation(1);          // landscape: 320 x 170
  tft.setBrightness(200);

  canvas.setColorDepth(16);
  canvas.setPsram(true);
  if (!canvas.createSprite(320, 170)) {
    canvas.setPsram(false);
    canvas.createSprite(320, 170);
  }
  randomSeed(esp_random());
  resetGame();
}

void loop() {
  if (millis() - lastFrame < 33) return;   // about 30 frames per second
  lastFrame = millis();

  bool m = digitalRead(PIN_BTN_MODE);
  bool a = digitalRead(PIN_BTN_ACTION);
  bool modePressed   = (lastMode == HIGH && m == LOW);
  bool actionPressed = (lastAction == HIGH && a == LOW);
  lastMode = m; lastAction = a;

  if (modePressed) {
    mode = (mode + 1) % NUM_MODES;
    if (mode == 1) resetGame();
  }

  switch (mode) {
    case 0:
      if (actionPressed) spawnHearts();
      runPet();
      break;
    case 1:
      runGame(actionPressed);
      break;
    case 2:
      if (actionPressed) themeIdx = (themeIdx + 1) % 4;
      runTitle();
      break;
  }
  drawModeDots();
  canvas.pushSprite(0, 0);
}
