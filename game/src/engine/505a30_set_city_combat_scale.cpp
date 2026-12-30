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
struct __attribute__((aligned(8))) G11Se : AppObj {
    int set_city_combat_scale(int x);
};
int G11Se::set_city_combat_scale(int x)
{
    field_23064 = x;
    return 1;
}
