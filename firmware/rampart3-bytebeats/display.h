// display functions/defines

extern float global_volume;

#define DISPLAY_TIME 2000 // time in ms to display numbers on LEDS

enum {
  MODE_PLAY = 0,
  MODE_CONFIG,
  MODE_COUNT   // how many modes we got
};

int display_mode = 0;
uint8_t display_repeats = 0;

int32_t display_timer;

// display functions


typedef struct {
  int x;
  int y;
  const char* str;
} pos_t;

/* draw a circle gauge 8 pixels line in a half circle.
    int data curren value, 1 - 100
    int centerX, centerY, placement on screen assuming 128x32
*/
void drawCircle( int data, int centerX = 64, int centerY = 16) {
  int pointerLength = 6;
  int angle = map(data, 0, 100, -180, 0); // Map the data to an angle
  float radian = DEG_TO_RAD * angle; // Convert the angle to radian
  int x = round(centerX + (pointerLength * cos(radian)));
  int y = round(centerY + (pointerLength * sin(radian)));
  //drawLine(centerX, centerY, x, y);
  display.drawLine(centerX, centerY, x, y, SSD1306_WHITE);
  //display.display(); // Update screen with each newly-drawn
}

//// {x,y} locations of play screen items
const int step_text_pos[] = { 0, 15, 16, 15, 32, 15, 48, 15, 64, 15, 80, 15, 96, 15, 112, 15 };

const pos_t line_1_1    = {.x = 0,  .y = 8, .str = "bpm:%3d" };
const pos_t line_1_2  = {.x = 36, .y = 8, .str = "trs:%+2d" };
const pos_t line_1_3  = {.x = 100, .y = 8, .str = "seq:%d" };
const pos_t line_2_1    = {.x = 0,  .y = 22, .str = "" };
const pos_t line_2_2   = {.x = 36, .y = 22, .str = "" };
const pos_t line_2_3   = {.x = 100, .y = 22, .str = "" };
const pos_t line_3_1 = { .x = 0, .y = 30,  .str = "" };
const pos_t line_3_2 = { .x = 28, .y = 30, .str = "" };
const pos_t line_3_3 = { .x = 100, .y = 30,  .str = "" };

const pos_t oct_text_offset = { .x = 3, .y = 10,  .str = "" };
const pos_t gate_bar_offset = { .x = 0, .y = -15, .str = "" };
const pos_t edit_text_offset = { .x = 3, .y = 22,  .str = "" };

const int gate_bar_width = 14;
const int gate_bar_height = 4;

void updateGauges() {
  drawCircle( global_volume * 100, line_1_3.x + 16, line_1_3.y ); // global volume
  //drawCircle( morph_in * 100, line_2_1.x + 16, line_2_1.y ); // morph
                                                             // 
  /*if (voice_number != 2) {
    drawCircle( harm_in * 100, line_2_2.x + 16, line_2_2.y ); // harm
    drawCircle( position_in * 100, line_3_3.x + 16, line_3_3.y ); // position
  }*/
  //drawCircle( timbre_in * 100, line_2_3.x + 16, line_2_3.y ); //  timbre
}

void displaySplash() {
  display.clearDisplay();
  display.setFont(&myfont);
  display.setTextColor(WHITE, 0);
  display.drawRect(0, 0, dw - 1, dh - 1, WHITE);
  display.setCursor(10, 16);
  display.print("bytebeats");
  display.display();
}

//  render samples of the running bytebeat function

#define SCOPE_WIDTH  128   // one sample per pixel column, must be a power of 2
#define SCOPE_HEIGHT 32

static int16_t scope_buffer[SCOPE_WIDTH];
static volatile uint32_t scope_index = 0; // total samples written so far

// call from the audio loop after each sample has been computed
inline void scope_push(int16_t v) {
  scope_buffer[scope_index & (SCOPE_WIDTH - 1)] = v;
  scope_index++;
}

// draw the last 128 samples: newest at the left edge, sweeping left->right.
// Top row shows state:  bank:prog   T:<delay ms>   F:<feedback %>   <mode>
//   mode: off = delay off | dly = delay on, pots on delay | pat = delay on, pots on pattern
void drawScope(int bank, int prog, int t_ms, int f_pct, int mode) {
  uint32_t newest = scope_index - 1;
  display.clearDisplay();

  // status line (font is 6 px wide, 7 px tall; row 0)
  display.setFont(&myfont);
  display.setTextColor(WHITE, 0);
  display.setCursor(line_1_1.x, line_1_1.y);
  display.print(bank);
  display.print(':');
  display.print(prog);
  display.setCursor(line_1_2.x, line_1_2.y);
  display.print("T:");
  display.print(t_ms);
  display.print("ms");
  display.setCursor(line_1_3.x, line_1_3.y);
  display.print("F:");
  display.print(f_pct);
  //display.print('%');
  /*
  display.setCursor(110, 0);
  if (mode == 0)       display.print("off");
  else if (mode == 1)  display.print("dly");
  else                 display.print("pat");
*/
  // scope in the remaining rows (y = 8..31)
  for (int x = 0; x < SCOPE_WIDTH; x++) {
    int32_t v = scope_buffer[(newest - x) & (SCOPE_WIDTH - 1)];
    int y = 20 + (int)((v * 11) / 32767);      // mid 20, +/-11 rows
    if (y < 8) y = 8;
    if (y > SCOPE_HEIGHT - 1) y = SCOPE_HEIGHT - 1;
    display.drawPixel(x, y, SSD1306_WHITE);
  }
  display.display();
}

