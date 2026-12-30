#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a1.h"
void __cdecl op_getoutnow(GameScript *vm)
{
    GameScript *g = vm;
    EngUnit *u;
    if (fetch_unit(g, &u)) {
        if (u->flags & 0x1c00000)
            ((B4245a0 *)u)->army_exit_site();
        else
            g->set_error_message(g_572a24);
    }
}
