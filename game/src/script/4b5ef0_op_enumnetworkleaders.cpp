#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_enumnetworkleaders(GameScript *vm)
{
    int r = ((W2Net *)g_5cd358)->net_count_players_with_leader();
    VM_PUSH_LOCALVAL(vm, 1, r);
}
