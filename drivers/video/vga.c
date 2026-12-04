#include "vga.h"

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_ADDRESS 0xB8000

void print_str(const char *str, unsigned char color) {
  char *vid_mem = (char *)0xB8000;
  int i = 0;
  while (str[i] != '\0') {
    vid_mem[i * 2] = str[i];
    vid_mem[i * 2 + 1] = color;
    i++;
  }
}

void print_c(unsigned char c, unsigned char color, int x, int y) {
  if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT) {
    return;
  }

  unsigned char *vid_mem = (unsigned char *)VGA_ADDRESS;
  int offset = (y * VGA_WIDTH + x) * 2;

  vid_mem[offset] = c;
  vid_mem[offset + 1] = color;
}

void clear(void) {
  char *vid_mem = (char *)0xB8000;
  for (int i = 0; i < 80 * 25; i++) {
    vid_mem[i * 2] = ' ';
    vid_mem[i * 2 + 1] = 0x07;
  }
}
