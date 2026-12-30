#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
void __cdecl ai_plan_attack_path_done_thunk(void *p, int *q)
{
    ((G8Cs *)p)->ai_plan_attack_analyze_path(q);
}
