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
struct __attribute__((aligned(8))) G10K : AppObj {
    int ui_is_spell_cast_mode();
};
int G10K::ui_is_spell_cast_mode()
{
    int v = f1b8;
    if (v == 2 || v == 3 || v == 4)
        return 1;
    return 0;
}
