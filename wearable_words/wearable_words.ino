/*
  ~*~ WEARABLE PIN WORDS ~*~
  WIGNYC Wearable Workshop
  Board: LilyGo T-Display S3

  WHAT IT DOES
    Shows a big word on your screen with twinkling sparkles.
    LEFT button  = next word
    RIGHT button = next color

  HOW TO MAKE IT YOURS
    Change the words and colors in the EDIT ME section below.
    Then click Upload (the right arrow) at the top.

  Library needed: LovyanGFX (Tools > Manage Libraries)
  Board setting:  ESP32S3 Dev Module
                  USB CDC On Boot: Enabled
                  PSRAM: OPI PSRAM
*/

#define LGFX_USE_V1
#include <LovyanGFX.hpp>


// =====================================================
//   EDIT ME: change the words and colors here!
// =====================================================

// (This little box lets every word carry a font number. Leave it as is.)
struct Word { const char* text; int style; };

// Your words, each with a font style number.
// Keep each word short (about 10 letters or less per line).
// Each line looks like:  {"your word", font number},
// Want two lines? Put \n where the line breaks, like "build play\nconnect".
//
// FONT STYLES:
//   1 = Bold      (clean and chunky)
//   2 = Gamer     (square, techy)
//   3 = Script    (curly and cute)
//   4 = Fancy     (serif, slanted)
//   5 = Retro     (typewriter)
const Word words[] = {
  {"build play\nconnect", 3},
  {"WIGNYC",     1},
  {"player 1",   2},
  {"level up!",  2},
  {"indie dev",  3},
  {"cozy gamer", 3},
  {"pixel pal",  5},
  {"made by me", 3},
  {"game dev",   2},
  {"NYC gamer",  1},
  {"super cute", 4},
};

// Your color choices. Each line is:  background, then text
// Colors are made from RED, GREEN, BLUE numbers, from 0 to 255.
// Try making up your own!
const int colors[][6] = {
  //  background          text color
  {255, 214, 230,    214,  51, 132},   // pink
  {225, 214, 255,    102,  51, 204},   // lavender
  {205, 245, 230,      0, 128,  96},   // mint
  {255, 228, 205,    230, 100,  60},   // peach
  {200, 230, 255,     20,  90, 200},   // sky blue
  { 30,  20,  60,    255, 150, 220},   // night (dark with neon pink)
};

// Twinkling sparkles around your word.
// true = sparkles on,  false = sparkles off
const bool SPARKLES = true;

// =====================================================
//   END OF EDIT ME. Everything below runs the screen.
// =====================================================


// ---------- Screen setup (no need to change this part) ----------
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

// The two buttons on the board
#define BUTTON_LEFT  0
#define BUTTON_RIGHT 14

// Counts how many words and colors you made (don't change these two lines)
const int NUM_WORDS  = sizeof(words) / sizeof(words[0]);
const int NUM_COLORS = sizeof(colors) / sizeof(colors[0]);

// Which word and color are showing right now
int wordNumber  = 0;
int colorNumber = 0;

// The colors on screen right now (the sparkles need these)
uint16_t currentBackground = 0;
uint16_t currentText = 0;

// Where the 8 sparkles sit on the screen (x across, y down)
const int NUM_SPARKLES = 8;
const int sparkleX[] = { 30,  75, 160, 245, 290,  30, 160, 290};
const int sparkleY[] = { 30,  30,  28,  30,  30, 140, 142, 140};
int sparkleSize[8];   // remembers how big each sparkle is


// ---------- Draw one sparkle (a four-pointed star) ----------
void drawSparkle(int x, int y, int size, uint16_t color) {
  tft.fillTriangle(x, y - size, x - size / 4, y, x + size / 4, y, color);   // up
  tft.fillTriangle(x, y + size, x - size / 4, y, x + size / 4, y, color);   // down
  tft.fillTriangle(x - size, y, x, y - size / 4, x, y + size / 4, color);   // left
  tft.fillTriangle(x + size, y, x, y - size / 4, x, y + size / 4, color);   // right
}


// ---------- Make the sparkles twinkle ----------
void twinkle() {
  for (int i = 0; i < NUM_SPARKLES; i++) {
    // sin() makes a smooth wave, so each sparkle grows and shrinks.
    // The "i" makes every sparkle twinkle at a different time.
    float wave = (sin(millis() / 350.0 + i * 1.3) + 1) / 2;   // from 0 to 1
    int size = 3 + (int)(wave * 9);                           // from 3 to 12

    if (size != sparkleSize[i]) {                             // only redraw if it changed
      tft.fillRect(sparkleX[i] - 13, sparkleY[i] - 13, 27, 27, currentBackground);  // erase old
      drawSparkle(sparkleX[i], sparkleY[i], size, currentText);                     // draw new
      sparkleSize[i] = size;
    }
  }
}


// ---------- Pick a font for the current word ----------
void chooseFont() {
  int style  = words[wordNumber].style;
  const char* text = words[wordNumber].text;
  int length = strlen(text);

  // If the word has two lines, size the font for the longer line
  const char* lineBreak = strchr(text, '\n');
  if (lineBreak != NULL) {
    int firstLine  = lineBreak - text;
    int secondLine = strlen(lineBreak + 1);
    length = (firstLine > secondLine) ? firstLine : secondLine;
  }

  if (style == 2) {
    tft.setFont(&fonts::Orbitron_Light_24);          // gamer
  } else if (style == 3) {
    tft.setFont(&fonts::Yellowtail_32);              // script
  } else if (style == 4) {
    tft.setFont(&fonts::FreeSerifBoldItalic24pt7b);  // fancy
  } else if (style == 5) {
    tft.setFont(&fonts::FreeMonoBold18pt7b);         // retro
  } else {
    tft.setFont(&fonts::FreeSansBold24pt7b);         // bold (also the default)
  }

  // Long words in the bold or fancy fonts shrink so they still fit
  if (length > 10 && (style == 1 || style == 4)) {
    tft.setFont(&fonts::FreeSansBold18pt7b);
  }
}


// ---------- Draw the screen ----------
void showScreen() {
  // Turn the RED, GREEN, BLUE numbers into colors
  uint16_t background = tft.color565(colors[colorNumber][0], colors[colorNumber][1], colors[colorNumber][2]);
  uint16_t textColor  = tft.color565(colors[colorNumber][3], colors[colorNumber][4], colors[colorNumber][5]);

  // Remember them so the sparkles can use the same colors
  currentBackground = background;
  currentText = textColor;

  // Paint the background
  tft.fillScreen(background);

  // Draw a rounded border in the text color
  tft.drawRoundRect(6, 6, 308, 158, 16, textColor);
  tft.drawRoundRect(9, 9, 302, 152, 14, textColor);

  // Pick the font for this word
  chooseFont();

  // Write the word in the middle of the screen
  tft.setTextColor(textColor, background);
  tft.setTextDatum(middle_center);
  const char* text = words[wordNumber].text;
  const char* lineBreak = strchr(text, '\n');     // is there a line break?
  if (lineBreak == NULL) {
    tft.drawString(text, 160, 85);                // one line, in the middle
  } else {
    char firstLine[24];                           // two lines, one above the other
    int count = lineBreak - text;
    if (count > 23) count = 23;
    strncpy(firstLine, text, count);
    firstLine[count] = 0;
    tft.drawString(firstLine, 160, 62);
    tft.drawString(lineBreak + 1, 160, 112);
  }

  // The screen was just repainted, so the sparkles start fresh
  for (int i = 0; i < NUM_SPARKLES; i++) {
    sparkleSize[i] = -1;
  }
}


// ---------- Starts once when the wearable pin turns on ----------
void setup() {
  pinMode(15, OUTPUT);          // turns on power for the screen
  digitalWrite(15, HIGH);

  pinMode(BUTTON_LEFT, INPUT_PULLUP);
  pinMode(BUTTON_RIGHT, INPUT_PULLUP);

  tft.init();
  tft.setRotation(1);           // sideways, like a landscape photo
  tft.setBrightness(200);       // 0 = dark, 255 = brightest

  showScreen();
}


// ---------- Keeps running over and over ----------
void loop() {
  // LEFT button pressed: next word
  if (digitalRead(BUTTON_LEFT) == LOW) {
    wordNumber = wordNumber + 1;
    if (wordNumber >= NUM_WORDS) {
      wordNumber = 0;           // go back to the first word
    }
    showScreen();
    delay(250);                 // short pause so one press = one change
  }

  // RIGHT button pressed: next color
  if (digitalRead(BUTTON_RIGHT) == LOW) {
    colorNumber = colorNumber + 1;
    if (colorNumber >= NUM_COLORS) {
      colorNumber = 0;          // go back to the first color
    }
    showScreen();
    delay(250);
  }

  // Keep the sparkles twinkling (if you left SPARKLES set to true)
  if (SPARKLES) {
    twinkle();
  }
}
