#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_t49cd50.h"
struct Q {
    void a(int *, int *, int *, int *) __asm__("__ZN4Self18army_helper_5284c0EPiS0_S0_S0_");
    void b(int, int, int) __asm__("__ZN6G1DImp11fx_set_initEiii");
    void d(int, int) __asm__("__ZN7T4b052018army_helper_4b0520Eii");
};
struct Self : ArmyA {
    void army_tu_41dc40();
};
void Self::army_tu_41dc40()
{
    int l0, l1, l2, l3;
    ((Q *)&slots[f50])->a(&l3, &l2, &l1, &l0);
    ((Q *)&PF(this, char, 2248))->b(l3, l2, id);
    if (PF(this, T49cd50 *, 88))
        PF(this, T49cd50 *, 88)->army_fwd_49cd50(l1, l0);
    ((Q *)&PF(this, char, 2224))->d(l1, l0);
}
