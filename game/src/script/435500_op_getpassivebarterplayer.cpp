#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_getpassivebarterplayer(GameScript *vm)
{
    int r = ((W2Bart *)g_584cd4)->barter_passive_player();
    VM_PUSH_LOCALVAL(vm, 1, r);
}
