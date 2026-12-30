#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct W {
    void a(int) __asm__("__ZN3Map10tile_flagsEi");
    int b(int, void *) __asm__("__ZN4D2Bo9best_slotEjPc");
};
extern double g_54d428;
struct Self {
    void army_tu_419520(int a);
    W *g() __asm__("__ZN4G9Ct7map_getEv");
    int c() __asm__("__ZN5G8Ent18army_has_prisonersEv");
    int d() __asm__("__ZN5G8Ent26army_prisoners_unconsciousEv");
    void e(int) __asm__("__ZN5ArmyH19army_spend_movementEi");
};
void Self::army_tu_419520(int a)
{
    g()->a(a);
    int r = g()->b(a, this);
    if (c() == 1 && d() == 1)
        r += (int)((double)r * g_54d428);
    e(-r);
}
