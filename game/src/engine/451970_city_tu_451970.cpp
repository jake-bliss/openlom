#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern GameScript *game_script_vm;
extern int g_5792a8, g_5792ac;
struct VM2 {
    void run(int, int);
};
struct Self : Entity {
    __int64 city_tu_451970();
};
__int64 Self::city_tu_451970()
{
    ScriptValue v;
    GameScript *vm = game_script_vm;
    VM_PUSH_LOCALVAL(vm, 1, PF(this, int, 80));
#ifdef __LP64__
    ((GameScript *)game_script_vm)->exec_value_sv(*(ScriptValue *)&g_5792a8);
#else
    ((VM2 *)game_script_vm)->run(g_5792a8, g_5792ac);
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
