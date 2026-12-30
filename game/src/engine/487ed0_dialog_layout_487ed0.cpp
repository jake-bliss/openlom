#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/hud_time.h"
extern int g_58364c;
struct D3Pool487ed0 {
    void *graphic_get_page(int id) __asm__("__ZN8G6ImpArr16graphic_get_pageEi");
};
extern D3Pool487ed0 imp_table;
struct D3Win487ed0 {
    void f496340(void *p, int a, int b, int c) __asm__("__ZN5D4Pl218surface_blit_keyedEP4D4Spiih");
};
struct D3Cnt487ed0 {
    void *p;
    int a, b, c, d;
    D3Cnt487ed0(void *pp, int aa, int bb, int cc, int dd) { g_58364c = g_58364c + 0x14; p = pp; a = aa; b = bb; c = cc; d = dd; }
    ~D3Cnt487ed0() { g_58364c = g_58364c - 0x14; }
};
void __stdcall dialog_layout_487ed0(int sel, int id)
{
    int t[42];
    t[8] = 0x25;
    t[9] = 0x25;
    t[12] = 0xf;
    t[13] = 0x3c;
    t[14] = 0x3c;
    t[5] = 0x3c;
    t[7] = 0x3c;
    t[15] = 0xf;
    t[36] = 0x11a;
    t[40] = 0x11a;
    t[41] = 0x11a;
    t[4] = 0xf;
    t[6] = 0xf;
    t[28] = 0x6c;
    t[29] = 0x6c;
    t[30] = 0x6c;
    t[31] = 0x6c;
    t[2] = 0x26;
    t[3] = 0x26;
    t[35] = 0xbc;
    t[39] = 0xbc;
    t[10] = 5;
    t[11] = 0x45;
    t[0] = 6;
    t[1] = 0x46;
    t[33] = 0;
    t[34] = 0x5e;
    t[37] = 0;
    t[38] = 0x5e;
    t[24] = 0;
    t[25] = 0;
    t[26] = 0;
    t[27] = 0;
    t[32] = 0xd8;
    t[16] = 0x58;
    t[17] = 0xa0;
    t[18] = 0xc4;
    t[19] = 0x7c;
    t[20] = 0xd6;
    t[21] = 0x8e;
    t[22] = 0x6a;
    t[23] = 0xb2;
    D3Win487ed0 *w = (D3Win487ed0 *)imp_table.graphic_get_page(id);
    if (w != 0) {
        D3Cnt487ed0 o(w, t[sel + 0x10], 0x112, 0x12, 0x12);
        int y = t[sel];
        int x = t[sel + 8];
        int i = 0;
        do {
            w->f496340(&o, *(int *)((char *)t + i + 0x84) + x, y + *(int *)((char *)t + i + 0x60), 0);
            i += 4;
        } while (i < 0x24);
    }
}
