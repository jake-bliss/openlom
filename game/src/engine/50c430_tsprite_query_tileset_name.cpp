#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
extern GameScript *g_vm;
extern ScriptValue terrain_sprite_tileset_proc;
struct Self : Entity {
    lom_uptr tsprite_query_tileset_name();
};
lom_uptr Self::tsprite_query_tileset_name()
{
    GameScript *pvm = g_vm;
    VM_PUSH_LOCALVAL(pvm, 1, id);
    g_vm->exec_value_sv(terrain_sprite_tileset_proc);
    GameScript *vm = g_vm;
    ScriptValue v = vm->pop_inline();
    int t = v.tag & 0xff;
    if (t == 0)
        return 0;
#ifdef __LP64__
    return t == 8 ? (lom_uptr)v.p : 0;
#else
    return v.u & ((t != 8) - 1);
#endif
}
