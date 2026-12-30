#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Q {
    void c(int) __asm__("__ZN5Ent4114army_set_stateEi");
};
#ifdef __LP64__
struct G6Spr401730 {
    void *vp;
    int a4;
};
#endif
struct ArmyH : ArmyA {
    void army_helper_401730(Entity *a);
};
void ArmyH::army_helper_401730(Entity *a)
{
    int *p = PF(a, int *, 88);
    if (p != 0) {
#ifdef __LP64__
        int v = ((G6Spr401730 *)p)->a4;
#else
        int v = p[1];
#endif
        if (v >= 0 && v <= 1)
            ((Q *)a)->c(2);
    }
}
