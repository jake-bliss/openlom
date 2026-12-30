#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g6sw.h"
struct K4f6830 : G6Sw {
    void m() __asm__("__Z19render_thunk_49d880v");
};
struct T4f6830 {
    virtual void vp_();
    char p[0x1c];
    char lom_gap_0[28]; int f20; char lom_gap_1[4]; int  f24; char lom_gap_2[4]; int  f28;
    K4f6830 *f2c;
    char p30[4];
    char lom_gap_3[4]; unsigned char f34;
    void s(int) __asm__("__ZN6Holder1fEi$51f95caa");
};
struct Holder6 : T4f6830 {
    virtual int vslot6(int);
};
int Holder6::vslot6(int)
{
    if (f2c == 0)
        return 0;
    f2c->m();
    if (f20 > 0)
        f20--;
    if (f20 == 0) {
        s(f24);
        lom_cst(8, &(f20),  (-1));
        f34 |= 2;
    } else if (f2c->imp_player_frame_count() > 1) {
        f34 |= 2;
    }
    return (f34 | 2) != 0;
}

__asm__(".weak_definition __ZTV7Holder6");
