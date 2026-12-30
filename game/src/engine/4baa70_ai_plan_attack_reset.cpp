#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/direct.h"
void G8Cs::ai_plan_attack_reset()
{
    EnterCriticalSection(this);
    G2C(int, 0x18) = 0;
    LeaveCriticalSection(this);
}
