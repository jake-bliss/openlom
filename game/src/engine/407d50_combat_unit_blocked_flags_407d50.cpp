#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/army_unit.h"
struct __attribute__((aligned(8))) G1BT : ArmyUnit {
    int combat_unit_blocked_flags_407d50();
};
int G1BT::combat_unit_blocked_flags_407d50()
{
    return (flags & 0x14000d00) != 0;
}
