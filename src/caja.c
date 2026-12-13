// The case of a cover (v1.5, themes with `caja = si`): the cover goes in the case's window, in perspective (gfx_image_quad),
// and the case picture, transparent in the window, over it. Measured on the PNGs of RETROLauncher's cases.
#include <gs_psm.h>
#include "caja.h"
#include "case_data.h"
#include "gfx.h"

static gfx_tex tex[2]; // 0: DVD (PS2), 1: CD (PS1)
static int state;      // 0 not tried, 1 in VRAM, -1 it did not fit

// the window's four corners as a share of the picture: TL, TR, BL, BR (x, y)
static const float win[2][8] = {
	{0.0000f, 0.0553f, 0.8650f, 0.1021f, 0.0123f, 0.8851f, 0.8650f, 0.9489f}, // 163 x 235
	{0.1209f, 0.2162f, 0.9137f, 0.2451f, 0.1194f, 0.7502f, 0.9069f, 0.7927f}, // 175 x 245
};

int caja_load(void)
{
	if (!state)
		state = gfx_tex_upload(&tex[0], case_dvd_pix, CASE_DVD_PW, CASE_DVD_H, GS_PSM_8, case_dvd_clut) &&
		                gfx_tex_upload(&tex[1], case_cd_pix, CASE_CD_PW, CASE_CD_H, GS_PSM_8, case_cd_clut) ? 1 : -1;
	return state > 0;
}

int caja_ok(void) { return state > 0; }

void caja_draw(int cd, const void *pix, int w, int h, int x, int y, int bw, int bh, int pct)
{
	int nw = cd ? CASE_CD_W : CASE_DVD_W, nh = cd ? CASE_CD_H : CASE_DVD_H;
	if (pct < 50 || pct > 300) pct = cd ? 150 : 105;
	float ch = bh * pct / 100.f, cw = ch * nw / nh;
	float x0 = x + (bw - cw) / 2, y0 = y + (bh - ch) / 2, cx[4], cy[4];
	for (int c = 0; c < 4; c++) cx[c] = x0 + win[cd][c * 2] * cw, cy[c] = y0 + win[cd][c * 2 + 1] * ch;
	gfx_image_quad(pix, w, h, cx, cy);
	gfx_sprite(&tex[cd], (int)(x0 + 0.5f), (int)(y0 + 0.5f), (int)(cw + 0.5f), (int)(ch + 0.5f), 0, 0, nw, nh, 0xFFFFFF);
}
