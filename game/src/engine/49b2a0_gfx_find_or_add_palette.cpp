#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
unsigned short *G6Gs::gfx_find_or_add_palette(unsigned char *rgb, void *u)
{
    unsigned short tmp[256];
    if (cache == 0) {
        cache = (unsigned short *)eng_dbg_alloc(cap << 9, eng_dbg_file, 0x3fa, 0);
        if (cache == 0)
            return 0;
    }
    g_58371c += cap << 9;
    unsigned sr = g_5853f0 & 0xff;
    unsigned sg = g_5853f8 & 0xff;
    unsigned sb = g_585400 & 0xff;
    for (int i = 0; i < 256; i++) {
        unsigned short g = (unsigned char)(rgb[i * 3 + 1] >> sg);
        unsigned short r = (unsigned char)(rgb[i * 3] >> sr);
        unsigned short b = (unsigned char)(rgb[i * 3 + 2] >> sb);
        tmp[i] = (g << pixel_green_shift) + (r << pixel_red_shift) + (b << pixel_blue_shift);
    }
    int best = 0, bestn = 0;
    int j;
    for (j = 0; j < used; j++) {
        int cnt = 0;
        for (int k = 0; k < 256; k++)
            if (tmp[k] == cache[j * 256 + k])
                cnt++;
        if (cnt == 256)
            return cache + j * 256;
        if (cnt > bestn) {
            best = j;
            bestn = cnt;
        }
    }
    if (used >= cap)
        return cache + best * 256;
    used++;
    for (int k = 0; k < 256; k++)
        cache[j * 256 + k] = tmp[k];
    return cache + j * 256;
}
