#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g1cfree40d760.h"
extern char g_556170[];
struct __attribute__((aligned(8))) L0c {
    char b[0xc];
    void f49dd20(const char *s) __asm__("__ZN4G6LsC1EPPc");
};
struct It43 {
    int f49b450(lom_iptr a, int b) __asm__("__ZN4E2Sn7sn_loadEPhPi");
};
struct Pool43 {
    It43 *graphic_get_imp(int id) __asm__("__ZN8G6ImpArr15graphic_get_impEi");
    int graphic_new_imp(lom_iptr a, L0c *l) __asm__("__ZN8G6ImpArr15graphic_new_impEll");
};
extern Pool43 imp_table;
extern int sprite_zoom_mode;
struct __attribute__((aligned(8))) B43be80 : G1CFree40d760 {
    char p00[0x28];
    char lom_gap_0[36]; int id;
    char p2c[0x50 - 0x2c];
    char lom_gap_1[8]; int h;
    int stamp;
    int bldg_tu_43be80();
};
int B43be80::bldg_tu_43be80()
{
    if (h < 0) {
        lom_uptr v = f43bfa0(sprite_zoom_mode);
        if (v == 0)
            return -1;
        L0c l;
        l.f49dd20(LOM_I2P(const char *, ( ( lom_ix ( id * 40 ) - 0 ) / 40 * 48 + 0 ) + LOM_P2I(&g_556170)));
        h = imp_table.graphic_new_imp(v, &l);
        stamp = sprite_zoom_mode;
        return h;
    }
    int g = sprite_zoom_mode;
    if (stamp != g) {
        lom_uptr b = f43bfa0(g);
        if (b == 0)
            return -1;
        It43 *p = imp_table.graphic_get_imp(h);
        if (p == 0)
            return -1;
        if (p->f49b450(b, 0) == 0)
            return -1;
        stamp = sprite_zoom_mode;
        ((ResMgr *)&g_584ae8)->state_reset_4f6670(p);
    }
    return h;
}
