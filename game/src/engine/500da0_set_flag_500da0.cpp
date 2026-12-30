#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/app_obj.h"
struct __attribute__((aligned(8))) G10Sf : AppObj {
    void set_flag_500da0(int a);
};
void G10Sf::set_flag_500da0(int a)
{
    f2be8.field_4 = a;
    if (f2be8.f214 == 0)
        field_22efc = (char)f2be8.field_4;
}
