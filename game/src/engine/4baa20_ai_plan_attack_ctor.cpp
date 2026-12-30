#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void *);
#include "../../include/lom/direct.h"
G8Cs *G8Cs::ai_plan_attack_ctor()
{
    lom_cst(8, &((*(int *)((char *)this + (32)))),  (0));
    lom_cst(8, &((*(int *)((char *)this + (56)))),  (0));
    G2C(int, 64) = 0;
    G2C(int, 68) = 0;
    G2C(int, 72) = 0;
    InitializeCriticalSection(this);
    return this;
}
