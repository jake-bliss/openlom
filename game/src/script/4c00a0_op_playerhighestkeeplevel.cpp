#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
#include "../../include/lom/engplayer.h"
void __cdecl op_playerhighestkeeplevel(GameScript *vm)
{
    EngPlayer *p;
    if (fetch_player(vm, &p)) {
        int t;
        int r = ((W2Pl *)p)->player_highest_keep_level(&t);
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
