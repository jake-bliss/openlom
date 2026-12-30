#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_getnumaiplayers(GameScript *vm)
{
    signed char a = ((W2Gp *)net_multiplayer_options)->net_option_at(1)->a;
    signed char b = ((W2Gp *)net_multiplayer_options)->net_option_at(1)->b;
    int r = a * b;
    VM_PUSH_LOCALVAL(vm, 1, r);
}
