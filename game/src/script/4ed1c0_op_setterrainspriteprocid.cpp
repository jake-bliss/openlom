#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_setterrainspriteprocid(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a;
    switch (v.tag & 0xff) {
    case 1: a = v.i; break;
    case 2: a = v.i >> 8; break;
    case 4: a = (int)v.f; break;
    default: goto err;
    }
    v = vm->pop_inline();
    switch (v.tag & 0xff) {
    case 1: ((B4ed190 *)g_5ae958)->map_sprite_set_proc_id(v.i, a); return;
    case 2: ((B4ed190 *)g_5ae958)->map_sprite_set_proc_id(v.i >> 8, a); return;
    case 4: ((B4ed190 *)g_5ae958)->map_sprite_set_proc_id((int)v.f, a); return;
    }
err:
    vm->throw_error(0xe);
}
