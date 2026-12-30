#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/army_unit.h"
struct __attribute__((aligned(8))) G2aSlotArr431160 : ArmyUnit {
    void *ui_find_first_active_431160(int unused);
};
void *G2aSlotArr431160::ui_find_first_active_431160(int unused)
{
    for (int i = 0; i < unit_count; i++) {
        void *r = slots[i].f529140();
        if (r)
            return r;
    }
    return 0;
}
