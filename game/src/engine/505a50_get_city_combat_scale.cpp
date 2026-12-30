#include "../../include/lom/unit.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/app_obj.h"
struct __attribute__((aligned(8))) G11Sf : AppObj {
    int get_city_combat_scale(int *out);
};
int G11Sf::get_city_combat_scale(int *out)
{
    *out = field_23064;
    return 1;
}
