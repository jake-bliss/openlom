#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
struct T525ee0 {
    int unit_set_custom_name(char *);
};
#endif
struct Q {
    void a(int);
};
struct ArmyH : ArmyA {
    void army_tu_41da40(int a);
};
#ifdef __LP64__
extern "C" void lom_army_set_name(void *army, char *name)
{
    ArmyH *h = (ArmyH *)army;
    ((T525ee0 *)&h->slots[h->f50])->unit_set_custom_name(name);
}
#else
void ArmyH::army_tu_41da40(int a)
{
    ((Q *)&slots[cur])->a(a);
}
#endif
