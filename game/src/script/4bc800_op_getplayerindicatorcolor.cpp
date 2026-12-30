#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/engplayer.h"
void __cdecl op_getplayerindicatorcolor(GameScript *vm)
{
    EngPlayer *pl_;
    GameScript *g = vm;
    unsigned c, b, a;
    if (fetch_player(g, &pl_)) {
        ((B474e70 *)&g_dialog_reg)->pixel16_to_rgb(&c, &b, &a, *(unsigned short *)((char *)pl_ + (72)));
        VM_PUSH_LOCALVAL(g, 1, c);
        VM_PUSH_LOCALVAL(g, 1, b);
        VM_PUSH_LOCALVAL(g, 1, a);
    }
}
