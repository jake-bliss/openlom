#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Q {
    int a() __asm__("__ZN5G11Id16unit_type_is_airEv");
    float b() __asm__("__ZN1T17army_helper_scaleEv");
};
struct ArmyH : ArmyA {
    float army_tu_41ae30();
};
float ArmyH::army_tu_41ae30()
{
    int i;
    float min;
    *(int *)&min = 0x4479f99a;
    for (i = 0; i < unit_count; i++)
        if (((Q *)&slots[i])->a())
            if (!(min < ((Q *)&slots[i])->b()))
                min = ((Q *)&slots[i])->b();
    return min;
}
