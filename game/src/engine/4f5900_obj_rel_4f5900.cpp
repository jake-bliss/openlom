#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
struct G10Rl;
struct G10Rl {
    G10Rl *p0;
    char b4;
    char p5[7];
    char lom_gap_0[8]; int ic;
    void obj_rel_4f5900(int a);
    int f4f5940() __asm__("__ZN5G10Dc18imp_handle_dec_refEv");
    void f4f5800() __asm__("__ZN5G10Fr15imp_record_freeEv");
};
void G10Rl::obj_rel_4f5900(int a)
{
    if (a != 0 || (b4 == 1 && f4f5940() != 0)) {
        G10Rl *q = p0;
        lom_cst(8, &(ic),  (0));
        if (q != 0) {
            q->f4f5800();
            p0 = 0;
        }
    }
}
