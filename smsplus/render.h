
#ifndef _RENDER_H_
#define _RENDER_H_

/* Pack RGB data into a 16-bit RGB 5:6:5 format */
#define MAKE_PIXEL(r, g, b)   (((r << 8) & 0xF800) | ((g << 3) & 0x07E0) | ((b >> 3) & 0x001F))

/* Used for blanking a line in whole or in part */
#define BACKDROP_COLOR      (0x10 | (vdp.reg[7] & 0x0F))


/* Set by main.cpp where the display has a framebuffer: all 224 lines of a
   Master System picture in the 224-line mode are then shown, centred (rows
   8..231). Without one, line-buffer video keeps a top margin of 24 rows and
   shows 212 of them. RP2040: line-buffer video only. */
#if PICO_RP2350
extern int render_full_224;
#else
#define render_full_224 0
#endif

/* Function prototypes */
void render_init(void);

void render_reset(void);

void render_bg_gg(int line);

void render_bg_sms(int line);

void render_obj(int line);

void render_line(int line);

void update_cache(void);

void palette_sync(int index);

void remap_8_to_16(int line);

void vramMarkTileDirty(int tile);

#endif /* _RENDER_H_ */
