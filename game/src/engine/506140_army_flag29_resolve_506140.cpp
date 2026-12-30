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
struct __attribute__((aligned(8))) G11Ai : ArmyUnit {
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    int f506190() __asm__("__ZN5G11Qa27army_stealth_cooldown_ticksEv");
    void army_flag29_resolve_506140();
};
void G11Ai::army_flag29_resolve_506140()
{
    if (f420580() != 0 && (flags & 0x20000000) != 0 && f5d4 == 0) {
        f5d4 = f506190();
        f5cc = 0;
        flags &= 0xdfffffff;
    }
}
