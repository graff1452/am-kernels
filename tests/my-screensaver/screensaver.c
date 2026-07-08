#include <am.h>
#include <klib.h>
#include <klib-macros.h>

#define STEPS 60

void draw(uint32_t color) {
  uint32_t row[400];
  for (int i = 0; i < 400; i++) row[i] = color;
  for (int y = 0; y < 300; y++) io_write(AM_GPU_FBDRAW, 0, y, row, 400, 1, false);
  io_write(AM_GPU_FBDRAW, 0, 0, NULL, 0, 0, true);
}

uint32_t colors[] = {
  0x000000, 0xff0000, 0x00ff00, 0x0000ff,
  0xffff00, 0xff00ff, 0x00ffff, 0xffffff
};

uint32_t current_color = 0x000000;

uint32_t interpolate(uint32_t from, uint32_t to, int step, int total_steps) {
  uint8_t r1 = (from >> 16) & 0xFF, g1 = (from >> 8) & 0xFF, b1 = from & 0xFF;
  uint8_t r2 = (to >> 16) & 0xFF,   g2 = (to >> 8) & 0xFF,   b2 = to & 0xFF;

  uint8_t r = r1 + (r2 - r1) * step / total_steps;
  uint8_t g = g1 + (g2 - g1) * step / total_steps;
  uint8_t b = b1 + (b2 - b1) * step / total_steps;

  return (r << 16) | (g << 8) | b;
}

int main() {
  ioe_init();

  uint32_t target_color = colors[0];
  int step = 0;
  unsigned long last = 0;
  int speed_up = 0;                          // NEW: tracks whether a (non-ESC) key is held

  while (1) {
    AM_INPUT_KEYBRD_T ev = io_read(AM_INPUT_KEYBRD);   // NEW: poll for a key event
    if (ev.keycode == AM_KEY_ESCAPE && ev.keydown) {   // NEW: ESC pressed -> quit
      halt(0);
    }
    else if (ev.keycode != AM_KEY_NONE) {              // NEW: any other key -> track held/released
      speed_up = ev.keydown;
    }

    unsigned long upt = io_read(AM_TIMER_UPTIME).us / 1000; // ms

    int threshold = speed_up ? 5 : 30;         // CHANGED: was hardcoded 30
    if (upt - last > threshold) {              // CHANGED: uses threshold now
      uint32_t color = interpolate(current_color, target_color, step, STEPS);
      draw(color);

      step++;
      if (step > STEPS) {
        current_color = target_color;
        target_color = colors[rand() % 8];
        step = 0;
      }

      last = upt;
    }
  }

  return 0;
}