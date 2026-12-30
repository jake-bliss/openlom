#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) ArmyR : GameScript {
    int army_reset_41da00();
};
int ArmyR::army_reset_41da00()
{
    int o = error_code;
    error_code = 0;
    error_aux = 0;
    return o;
}
