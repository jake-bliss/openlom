#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/c_g6sw.h"
struct G10Sh {
    virtual void vp_();
    char p[0x1c];
    char lom_gap_0[28]; int k20;
    char lom_gap_1[4]; char p2[8];
    char lom_gap_2[8]; G6Sw *k2c;
    void f4f5b30(int a) __asm__("__ZN6Holder1fEi$51f95caa");
};
struct Holder6 : G10Sh {
    virtual int vslot12(int a, int m);
};
extern int g_584ae4;
int Holder6::vslot12(int a, int m)
{
    g_584ae4++;
    if (m <= 0) {
        f4f5b30(a);
        lom_cst(8, &(k20),  (-1));
        return 1;
    }
    f4f5b30(a);
    m *= k2c == 0 ? 0 : k2c->imp_player_frame_count();
    lom_cst(8, &(k20),  (m));
    return 1;
}

__asm__(".weak_definition __ZTV7Holder6");
