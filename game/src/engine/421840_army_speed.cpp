#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
struct Self : Entity {
    int army_speed();
};
int Self::army_speed()
{
    int n = ((ArmyUnit *)this)->army_best_score(location);
    int t = ((ArmyUnit *)this)->army_slot_4209c0() * (n + 1);
    if (t < 1)
        t = 1;
    return 100 / t;
}
