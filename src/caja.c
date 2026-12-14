// The case of a cover (v1.5, themes with `caja = si`): the cover goes in the case's window, in perspective (gfx_image_quad),
// and the case picture, transparent in the window, over it (gfx_image_a). Measured on the PNGs of RETROLauncher's cases.
// The pictures are CT16 in EE RAM, streamed through the cover slot each time: the VRAM pool has no room for textures.
#include <kernel.h>
#include "caja.h"
#include "case_data.h"
#include "gfx.h"

static int state; // 0 not tried, 1 ready

// the window's four corners as a share of the picture: TL, TR, BL, BR (x, y)
static const float win[2][8] = {
	{0.0000f, 0.0553f, 0.8650f, 0.1021f, 0.0123f, 0.8851f, 0.8650f, 0.9489f}, // 163 x 235
	{0.1209f, 0.2162f, 0.9137f, 0.2451f, 0.1194f, 0.7502f, 0.9069f, 0.7927f}, // 175 x 245
};

int caja_load(void)
{
	if (!state) { // the pictures are read by DMA: written back from the D-cache once
		SyncDCache((void *)case_dvd_pix, (unsigned char *)case_dvd_pix + sizeof(case_dvd_pix));
		SyncDCache((void *)case_cd_pix, (unsigned char *)case_cd_pix + sizeof(case_cd_pix));
		state = 1;
	}
	return 1;
}

int caja_ok(void) { return state > 0; }

void caja_draw(int cd, const void *pix, int w, int h, int x, int y, int bw, int bh, int pct)
{
	int nw = cd ? CASE_CD_W : CASE_DVD_W, nh = cd ? CASE_CD_H : CASE_DVD_H, pw = cd ? CASE_CD_PW : CASE_DVD_PW;
	if (pct < 50 || pct > 300) pct = cd ? 150 : 105;
	float ch = bh * pct / 100.f, cw = ch * nw / nh;
	float x0 = x + (bw - cw) / 2, y0 = y + (bh - ch) / 2, cx[4], cy[4];
	for (int c = 0; c < 4; c++) cx[c] = x0 + win[cd][c * 2] * cw, cy[c] = y0 + win[cd][c * 2 + 1] * ch;
	gfx_image_quad(pix, w, h, cx, cy);
	gfx_image_a(cd ? (const void *)case_cd_pix : (const void *)case_dvd_pix, pw, nw, nh, (int)(x0 + 0.5f), (int)(y0 + 0.5f),
	            (int)(cw + 0.5f), (int)(ch + 0.5f));
}
