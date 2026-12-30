#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/c_g9sp.h"
#include "../../include/lom/types/army_unit.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
int __stdcall army_command_move_to(int id, int a)
{
    Entity *e = g_state.find(id, 0);
    if (e == 0)
        return 0;
    short r = (short)((G9Sp *)e)->f4ee130(a);
#ifdef __LP64__
    lom_dbg_tn("amv", id, a, lom_cld(8, &(e->location)), r);
#endif
    ((ArmyUnit *)e)->command = 8;
    PF(e, char, 377) = 0;
    ((ArmyUnit *)e)->command_arg = r;
    return 1;
}
