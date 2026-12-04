#ifndef DRIVERS_VIDEO_VGA_H
#define DRIVERS_VIDEO_VGA_H

void print_str(const char *str, unsigned char color);
void print_c(unsigned char c, unsigned char color, int x, int y);
void clear(void);

#endif
