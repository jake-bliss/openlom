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
struct __attribute__((aligned(8))) G11A : AppObj {
    int get_22ef0_51a850();
};
int G11A::get_22ef0_51a850()
{
    return field_22ef0;
}
