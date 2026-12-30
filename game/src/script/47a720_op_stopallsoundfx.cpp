#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_stopallsoundfx(GameScript *vm)
{
    ((W2Snd *)&g_585408)->sound_stop_all_channels();
}
