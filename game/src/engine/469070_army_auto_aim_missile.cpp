#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
struct G3EUnit : ArmyUnit {
    void army_auto_aim_missile();
};
void G3EUnit::army_auto_aim_missile()
{
    if (f420620() == 0 && f4205e0() != 0) {
        int r = army_find_best_missile_target();
        if (0 < r) {
            command = 2;
            fc1 = 0;
            command_arg = (short)r;
        }
    }
}
