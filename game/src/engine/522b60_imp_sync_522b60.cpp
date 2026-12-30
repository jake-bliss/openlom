#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
extern char imp_action_names[];
struct __attribute__((aligned(8))) D2Lc {
    char p[12];
    void f49dd50(void *s, int z) __asm__("__ZN4G6LsC1EPPci");
};
extern int sprite_zoom_mode;
struct __attribute__((aligned(8))) D2Rj {
    char p00[0x24];
    char lom_gap_0[36]; unsigned f24;
    char lom_gap_1[4]; unsigned f28;
    char lom_gap_2[4]; char p2c[0x3c0 - 0x2c];
    char lom_gap_3[56]; int f3c0;
    char p3c4[0x3d4 - 0x3c4];
    int f3d4;
    unsigned char *f523260(int v) __asm__("__ZN4D2Rk23unit_type_eval_imp_fileEi");
    void f521cd0(void *m) __asm__("__lom_abi_a2f6a476c4");
    int imp_sync();
};
int D2Rj::imp_sync()
{
    D2Lc loc;
    G8Ob *o;
    unsigned char *q;
    loc.f49dd50((void *)&imp_action_names, 0);
    if (f3c0 < 0) {
        q = f523260(sprite_zoom_mode);
        if (q == 0)
            return -1;
        f3c0 = ((G8Im *)&imp_table)->graphic_new_imp(LOM_P2I(q), &loc);
        f3d4 = sprite_zoom_mode;
        o = ((G8Im *)&imp_table)->graphic_get_imp(f3c0);
        if (o != 0) {
            o->f49ab90(1);
            f521cd0(o);
            return f3c0;
        }
    } else {
        if (f3d4 == sprite_zoom_mode)
            return f3c0;
        q = f523260(sprite_zoom_mode);
        if (q == 0)
            return -1;
        o = ((G8Im *)&imp_table)->graphic_get_imp(f3c0);
        if (o == 0)
            return -1;
        if (o->f49b450(q, (int *)&loc) == 0)
            return -1;
        f521cd0(o);
        f3d4 = sprite_zoom_mode;
        ((G8Ra *)&g_584ae8)->f4f6670(o);
    }
    return f3c0;
}
