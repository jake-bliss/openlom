#include "../../include/lom/unit.h"
struct SprB {
    int g(int a) __asm__("__ZN4G6Sw22imp_player_set_headingEi");
};
struct Holder {
    char pad[0x2c];
    char lom_gap_0[44]; SprB *spr;
    int f(int a) __asm__("__ZN6Holder1fEi$147de341");
};
int Holder::f(int a)
{
    if (spr == 0)
        return 0;
    return spr->g(a);
}
