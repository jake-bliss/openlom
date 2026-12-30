#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
struct Ent : Entity {
};
struct Self : EntityTable {
    int army_tu_420340(int owner);
};
int Self::army_tu_420340(int owner)
{
    for (int i = this->first_dynamic; i <= this->max_used; i++) {
        Ent *e = PF(this, Ent **, 16)[i];
        if (e && !e->class_id && e->owner == owner && ((~e->flags) & 0x100) && !((ArmyUnit *)e)->f407d50() && !((ArmyUnit *)e)->f420620() && !(e->flags & 0x4000000))
            return 0;
    }
    return 1;
}
