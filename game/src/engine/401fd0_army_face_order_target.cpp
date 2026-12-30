#include "../../include/lom/unit.h"
#include "../../include/lom/types/army_order.h"
#include "../../include/lom/game/core/engine.h"
struct ArmyH : ArmyA {
    void army_face_order_target(Entity *a);
};
void ArmyH::army_face_order_target(Entity *a)
{
    Entity *e = g_state.find(((ArmyOrder *)this)->f0c, 0);
    if (e == 0)
        e = g_state.find(((ArmyOrder *)this)->target, 0);
    if (e != 0)
        ((Entity *)a)->army_turn_toward(g_state.map.direction(a->location, e->location));
}
