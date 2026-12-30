#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_currentplayer(GameScript *vm)
{
    int x = current_player;
    VM_PUSH_LOCALVAL(vm, 1, x);
}
