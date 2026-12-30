#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/c_R1k.h"
#include "../../include/lom/types/army_order.h"
struct Msg {
    int a, b, c, d, e, f, g, h, i;
    char pad[0xec - 0x24];
};
extern int local_player_record_index;
extern R1k g_rec_5a7d90[];
struct ArmyH : ArmyUnit {
    void army_helper_403eb0(Entity *a);
};
void ArmyH::army_helper_403eb0(Entity *a)
{
    lom_cst(8, &(((ArmyOrder *)this)->kind),  (1));
    PF(a, int, 96) |= 2;
    int st = g_rec_5a7d90[local_player_record_index].state;
    if (a->owner == st || g_state.f47c9e0_call(a->owner)) {
        ((ArmyUnit *)this)->army_helper_401730(a);
        Msg s;
        s.a = lom_cld(8, &(a->id));
        s.a = lom_cld(8, &(a->id));
        s.a = lom_cld(8, &(a->id));
        s.a = lom_cld(8, &(a->id));
        s.f = ( lom_cld ( 8 , & ((ArmyOrder *)this)->dest ));
        s.b = -1;
        s.h = -1;
        s.c = -1;
        s.g = 0;
        s.i = 0;
        s.e = lom_cld(8, &(a->location));
        g_state.f47c6e0_2(&s, 0);
    }
}
