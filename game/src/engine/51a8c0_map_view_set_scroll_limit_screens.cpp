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
struct __attribute__((aligned(8))) G11Or : AppObj {
    void map_view_set_scroll_limit_screens(int a, int b);
};
void G11Or::map_view_set_scroll_limit_screens(int a, int b)
{
    if (!a) {
        field_22ef0 = a;
        return;
    }
    field_22ee0 = (0x280 - a * 640) >> 1;
    field_22ee4 = (0x180 - b * 384) >> 1;
    field_22ee8 = (a * 640 - 0x280) >> 1;
    field_22eec = (b * 384 - 0x180) >> 1;
    field_22ef0 = 1;
}
