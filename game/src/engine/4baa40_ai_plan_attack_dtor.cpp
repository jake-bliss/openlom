#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void *);
#include "../../include/lom/direct.h"
void G8Cs::ai_plan_attack_dtor()
{
    DeleteCriticalSection(this);
    void *p = lom_cs_arr(this);
    if (p != 0)
        f53385e(p, eng_dbg_file, 0x3f6, 0);
}
