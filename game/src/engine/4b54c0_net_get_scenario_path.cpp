#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
extern "C" char *__cdecl strcpy(char *, const char *);
#pragma intrinsic(strcpy)
char *__cdecl net_get_scenario_path()
{
    if ((char)scenario_name_proc == 6 && (scenario_name_proc & 0x100) == 0) {
        game_script_vm->f4d05e0(scenario_name_proc, LOM_GPAY(net_scenario_name_proc_value));
        G7Un *vm = game_script_vm;
        ScriptValue v;
        VM_POP_INTO(vm, v);
        char *s;
        unsigned t = v.tag & 0xff;
        if (t == 0)
            s = 0;
        else
#ifdef __LP64__
            s = t == 8 ? (char *)v.p : 0;
#else
            s = (char *)((t != 8) - 1 & v.u);
#endif
        if (s != 0)
            strcpy(net_scenario_path_buffer, s);
    }
    return net_scenario_path_buffer;
}
