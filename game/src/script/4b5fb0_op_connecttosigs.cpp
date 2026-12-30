#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
void __cdecl op_connecttosigs(GameScript *vm)
{
    int r = ((B4b6200 *)g_5cd358)->net_open(2);
    VM_PUSH_LOCALVAL(vm, 1, r ? -1 : 0);
}
