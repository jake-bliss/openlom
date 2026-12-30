#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern const char msg_invalid_spell_knowledge_access[];
int G8Bs::f4beef0(int i)
{
    if (i >= 0 && i < cnt)
        return (1 << (i & 0x1f) & data[i >> 5]) != 0;
    ((G8Rd *)&g_res)->f5047d0(msg_invalid_spell_knowledge_access);
    return 0;
}
