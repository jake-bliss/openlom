#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern GameScript *g_vm;
extern ScriptValue terrain_sprite_brain_proc;
void __stdcall army_helper_4ecd20(Entity *e, int b)
{
    GameScript *pvm = g_vm;
    VM_PUSH_LOCALVAL(pvm, 1, e->id);
    pvm = g_vm;
    VM_PUSH_LOCALVAL(pvm, 1, b);
    g_vm->exec_value_sv(terrain_sprite_brain_proc);
}
