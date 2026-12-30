#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
struct G11Fa : ArmyUnit {
    void army_flag29_apply_5070a0();
};
void G11Fa::army_flag29_apply_5070a0()
{
    if (f4c2330_call() > 0) {
        if (army_is_moving_stealthily() != 0)
            army_flag29_spread_506fb0(1);
    }
}
