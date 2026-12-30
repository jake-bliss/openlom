#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_clearmessages(GameScript *vm)
{
    ((W2Net *)g_5cd358)->net_clear_messages();
}
