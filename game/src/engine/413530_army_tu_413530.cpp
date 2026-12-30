#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Q {
    int a() __asm__("__ZN5MapB99near_freeEij");
};
Q *__stdcall helper4c6fc0(int, int) __asm__("__ZN4G9Ct7map_getEv");
struct ArmyH : ArmyA {
    int army_tu_413530(int a);
};
int ArmyH::army_tu_413530(int a)
{
    int t = this->f54;
#ifdef __LP64__
    return (helper4c6fc0(a, t)->*reinterpret_cast<int (Q::*)(int, unsigned)>(&Q::a))(a, t);
#else
    return helper4c6fc0(a, t)->a();
#endif
}
