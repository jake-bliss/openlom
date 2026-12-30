#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct R {
    Entity *a;
    Entity *b;
    int c;
};
struct QM {
    void walk(int, int, R *, int (__cdecl *)(Entity *, R *)) __asm__("__ZN4Self9fn_4a6e90EiilPFimlE");
};
int __cdecl cb4017b0(Entity *, R *) __asm__("__Z24army_nearest_enemy_visitP6EntityP1R");
lom_iptr __stdcall army_find_nearest_enemy_around(Entity *a, int b, int c)
{
    R r;
    r.a = a;
    r.b = 0;
    r.c = 9999;
    ((QM *)&g_state.map)->walk(b, c, &r, cb4017b0);
    return (lom_iptr)r.b;
}
