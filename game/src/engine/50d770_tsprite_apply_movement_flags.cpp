#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) Td50d770 {
    int f0; char lom_gap_0[4]; int  f4; char lom_gap_1[4]; int  f8; char lom_gap_2[4]; int  fc; char lom_gap_3[4]; int  f10;
};
struct L50d770 {
    Td50d770 *m(int) __asm__("__ZN4G7Ar7f4b0ee0Ei");
};
extern L50d770 g_5cd304;
struct __attribute__((aligned(8))) T50d770 {
    char p[0x1c];
    char lom_gap_0[28]; int f1c;
    char lom_gap_1[4]; char q[0x48 - 0x20];
    char lom_gap_2[40]; int f48;
    char lom_gap_3[4]; char r[0x54 - 0x4c];
    char lom_gap_4[8]; int f54;
    Map *get_map() __asm__("__ZN4G9Ct7map_getEv");
    void tsprite_apply_movement_flags();
};
void T50d770::tsprite_apply_movement_flags()
{
    Td50d770 *d = g_5cd304.m(f48);
    if (d != 0) {
        int c1 = f1c;
        int x0 = c1 % get_map()->lw;
        int c2 = f1c;
        int y0 = c2 / get_map()->lw;
        for (int j = 0; j < d->f8; j++) {
            for (int i = 0; i < d->fc; i++) {
                int loc = get_map()->loc_index(j + x0 + d->f0, i + y0 + d->f4);
                if (loc != f1c || f54 < 0)
                    get_map()->tsprite_mask_flags(loc, d->f10);
            }
        }
    }
}
