#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_stopambientloop(GameScript *vm)
{
    ((W2Snd *)&g_585408)->sound_stop_ambient_loop();
}
