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
    unsigned army_flag_bit11_407d80();
};
unsigned G1BT::army_flag_bit11_407d80()
{
    return (flags >> 11) & 1;
}
