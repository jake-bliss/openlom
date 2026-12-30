#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int g_5ae9c4;
struct Sc41f { int f51ab30(int, int, int, int) __asm__("__ZN7E4GBase3v10Eiiii"); };
extern Sc41f g_5876d0;
struct __attribute__((aligned(8))) Ar41f {
    char p[0x1c];
    char lom_gap_0[28]; int v;
    int army_center_view();
};
int Ar41f::army_center_view()
{
    g_5876d0.f51ab30(v % g_5ae9c4, v / g_5ae9c4, 0x140, 0xc0);
    return 1;
}
