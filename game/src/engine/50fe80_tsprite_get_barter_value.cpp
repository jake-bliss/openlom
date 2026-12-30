#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern GameScript *game_script_vm;
extern int terrain_sprite_barter_value_proc, tsprite_barter_value_proc_data;
struct VM2 {
    void run(int, int);
};
struct Self : Entity {
    __int64 tsprite_get_barter_value();
};
__int64 Self::tsprite_get_barter_value()
{
    ScriptValue v;
    GameScript *vm = game_script_vm;
    VM_PUSH_LOCALVAL(vm, 1, this->id);
#ifdef __LP64__
    ((GameScript *)game_script_vm)->exec_value_sv(*(ScriptValue *)&terrain_sprite_barter_value_proc);
#else
    ((VM2 *)game_script_vm)->run(terrain_sprite_barter_value_proc, tsprite_barter_value_proc_data);
#endif
    vm = game_script_vm;
    VM_POP_INTO(vm, v);
    int t = v.tag & 0xff;
    if (t == 1)
        return v.i;
    if (t == 2)
        return v.i >> 8;
    if (t == 4)
        return (__int64)*(float *)&v.i;
    vm->throw_error(0xe);
    return 1;
}
