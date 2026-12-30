#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_sendoptionsmessage(GameScript *vm)
{
    ((W2GS *)&g_state)->net_send_options_packet();
}
