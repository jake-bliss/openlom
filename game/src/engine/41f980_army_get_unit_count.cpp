#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct ArmyGL : ArmyA {
    int army_get_unit_count(int);
};
int ArmyGL::army_get_unit_count(int)
{
    return unit_count;
}
