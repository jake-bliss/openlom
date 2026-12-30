#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/c_t4b0670.h"
struct Self {
    virtual void vp_();
    int c() __asm__("__ZN4Self34army_visibility_for_current_playerEv");
    int d(int, int) __asm__("__ZN7Holder66vslot1Eii");
};
struct ArmyC : Self {
    virtual int vslot1(int a, int b);
};
int ArmyC::vslot1(int a, int b)
{
    if (!c())
        return 0;
    if (d(a, b))
        return 1;
    return ((T4b0670 *)&PF(this, char, 2224))->cls7_helper_4b0670(a, b, PF(this, int, 40), PF(this, int, 48)) != 0;
}

__asm__(".weak_definition __ZTV5ArmyC");
