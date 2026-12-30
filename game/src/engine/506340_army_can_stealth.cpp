#include "../../include/lom/unit.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/entity.h"
#include "../../include/lom/types/army_unit.h"
struct __attribute__((aligned(8))) G11Cm : ArmyUnit {
    int f4c2330() __asm__("__ZN1S1fEv$0add5e03");
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    int army_can_stealth();
};
struct G11Cg {
    G11Cm *f482ac0(int a, int b) __asm__("__ZN9GameState4findEii");
};
extern G11Cg g_5aa12c;
int G11Cm::army_can_stealth()
{
    if (unit_count > 3)
        return 0;
    if (f4c2330() <= 0)
        return 0;
    if (f420580() != 0 && f5d4 != 0)
        return 0;
    G11Cm *o = g_5aa12c.f482ac0(f5b4, 0);
    if (o != 0 && o->unit_count + unit_count > 3)
        return 0;
    return 1;
}
