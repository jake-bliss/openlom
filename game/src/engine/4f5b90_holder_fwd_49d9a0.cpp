#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) Spr {
    char pad[0xc];
    char lom_gap_0[12]; int f0c;
    int g() __asm__("__ZN4G6Sw21imp_player_step_frameEv");
};
struct Holder {
    char pad[0x2c];
    char lom_gap_0[44]; Spr *spr;
    int f(int a) __asm__("__ZN6Holder1fEi$1037416e");
};
int Holder::f(int a)
{
    Spr *s = spr;
    if (s == 0)
        return 0;
    lom_cst(8, &(s->f0c),  (a - 1));
    return s->g();
}
