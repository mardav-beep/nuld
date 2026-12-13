#pragma once
// Themes with `caja = si` (v1.5): the covers of PS2 games (DVD case) and PS1 games (CD case) are drawn inside a picture
// of their case, in perspective, as in RETROLauncher. The pictures are assets/cases/*.png (tools/case.py).
int caja_load(void); // once, between frames (a texture upload); 1 if the cases are in VRAM
int caja_ok(void);   // loaded
// a cover (CT16, w x h) in the case of a box x, y, bw x bh; pct: the case's height as a percent of the box's (0: default)
void caja_draw(int cd, const void *pix, int w, int h, int x, int y, int bw, int bh, int pct);
