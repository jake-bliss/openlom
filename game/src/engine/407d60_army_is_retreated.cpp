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
    unsigned army_is_retreated();
};
unsigned G1BT::army_is_retreated()
{
    return (flags >> 10) & 1;
}
