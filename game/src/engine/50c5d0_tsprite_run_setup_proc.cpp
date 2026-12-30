#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/terrain_sprite.h"
extern GameScript *game_script_vm;
extern int terrain_sprite_setup_proc, tsprite_setup_proc_data;
extern ScriptValue g_5ccaa8, g_5ccaa0, g_5cca98, g_5cca90, g_5cca88, g_5cca80, g_5cca78;
struct VM2 {
    void run(int, int);
};
struct Self : TerrainSprite {
    int tsprite_run_setup_proc();
};
int Self::tsprite_run_setup_proc()
{
    { GameScript *vm = game_script_vm; VM_PUSH_LOCALVAL(vm, 1, id); }
#ifdef __LP64__
    ((GameScript *)game_script_vm)->exec_value_sv(*(ScriptValue *)&terrain_sprite_setup_proc);
#else
    ((VM2 *)game_script_vm)->run(terrain_sprite_setup_proc, tsprite_setup_proc_data);
#endif
    g_5ccaa8 = vm_pop_raise(game_script_vm);
    if ((char)g_5ccaa8.tag == 0)
        return 0;
    g_5ccaa0 = vm_pop_raise(game_script_vm);
    if ((char)g_5ccaa0.tag == 0)
        return 0;
    g_5cca98 = vm_pop_raise(game_script_vm);
    if ((char)g_5cca98.tag == 0)
        return 0;
    g_5cca90 = game_script_vm->pop();
    if ((char)g_5cca90.tag == 0)
        return 0;
    g_5cca88 = vm_pop_raise(game_script_vm);
    if ((char)g_5cca88.tag == 0)
        return 0;
    g_5cca80 = game_script_vm->pop();
    if ((char)g_5cca80.tag == 0)
        return 0;
    g_5cca78 = vm_pop_raise(game_script_vm);
    return g_5cca78.tag & 0xff ? 1 : 0;
}
