#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Q {
    int a() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int b(Entity *) __asm__("__ZN5G11Ah24army_flag29_clear_506110EP5G11Ag");
};
struct R {
    Entity *a;
    Entity *b;
    int c;
};
int __cdecl army_nearest_enemy_visit(Entity *e, R *r)
{
    if (!((Q *)e)->a() && ((Q *)r->a)->b(e) && e->owner != r->a->owner) {
        int d = g_state.map.chebyshev(e->location, r->a->location);
        if (d < r->c) {
            r->b = e;
            r->c = d;
            if (d < 2)
                return 0;
        }
    }
    return 1;
}
