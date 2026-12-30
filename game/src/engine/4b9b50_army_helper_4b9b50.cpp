#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_G8Hr.h"
struct O58446c {
    lom_iptr f4b9a90(char *a, short *pal, int pct) __asm__("__ZN1L21army_helper_find_linkElli");
    LOM_VPI f4b9940(char *a, short *pal, int pct, int *out) __asm__("__ZN7T4b994029sprite_effect_palette_acquireElliPi");
};
extern O58446c g_58446c;
struct P4b9b50 : G8Hr_c {
    char *buf;
    int army_helper_4b9b50(char *a, short *pal, int pct);
};
int P4b9b50::army_helper_4b9b50(char *a, short *pal, int pct)
{
    int p = pct;
    if (p <= 0) {
        pool_release_ref_4b9b30();
        return 1;
    }
    if (buf != 0 && g_58446c.f4b9a90(a, pal, p) == (lom_iptr)buf)
        return 1;
    pool_release_ref_4b9b30();
    int flag;
    buf = (char *)g_58446c.f4b9940(a, pal, p, &flag);
    if (buf == 0)
        return 0;
    if (flag == 0) {
        for (int i = 0; i < 0x200; i += 2) {
            int r, g;
            g_res.f474e70_2(&r, &g, &pct, *(short *)(a + i));
            int idx = ((r + g + pct) / 3) & 0xff;
            if (p >= 100) {
                *(short *)(buf + i) = pal[idx];
            } else {
                int r2, g2, b2;
                g_res.f474e70_2(&r2, &g2, &b2, pal[idx]);
                *(short *)(buf + i) = g_res.f474ee0_2((r * (100 - p) + r2 * p) / 100, (g * (100 - p) + g2 * p) / 100, (pct * (100 - p) + b2 * p) / 100);
            }
        }
    }
    return 1;
}
