#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
#include "../../include/lom/engplayer.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumplayerheirs(GameScript *vm)
{
    EngPlayer *p;
    ScriptValue v = vm->pop_inline();
    if ((v.tag & 0xff) != 0 && fetch_player(vm, &p))
        ((B4c0780 *)p)->player_enum_heirs(vm, v.tag, LOM_SVV(v));
}
