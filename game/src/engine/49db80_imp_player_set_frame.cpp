#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g6sw.h"
struct T49db80 : G6Sw {
    int c0; char lom_gap_0[4]; int  c4; char lom_gap_1[4]; int  c8; char lom_gap_2[4]; int  cc; char lom_gap_3[4]; int  c10; char lom_gap_4[4]; int  c14; char lom_gap_5[4]; int  c18; char lom_gap_6[4]; int  c1c;
    char lom_gap_7[4]; char pad[0x3c - 0x20];
    char lom_gap_8[28]; int *l;
    int u() __asm__("__ZN4G6Sw21imp_player_step_frameEv");
    int imp_player_set_frame(int a);
};
int T49db80::imp_player_set_frame(int a)
{
    if (l != 0 && lom_cld(8, l) != 0) {
        int k = imp_player_frame_count();
        if (k < 2) {
            lom_cst(8, &(cc),  (-1));
            return u();
        }
        lom_cst(8, &(cc),  (a % k - 1));
        return u();
    }
    lom_cst(8, &(c1c),  (0));
    lom_cst(8, &(cc),  (0));
    return 0;
}
