#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern int spell_count;
void G8Tn::f4c10e0()
{
    (*(int *)lom_pl_field(this, 0x15b8)) = -1;
    player_free_historic_events();
    ((G8Bs *)((char *)this + (104)))->f4bee50(spell_count);
    f4bee00();
    G2C(int, 124) = 0;
    (*(unsigned *)lom_pl_field(this, 0x15d8)) = (*(unsigned *)lom_pl_field(this, 0x15d8)) & 0xffffff7f;
}
