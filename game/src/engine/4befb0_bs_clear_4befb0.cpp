#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern const char msg_invalid_spell_knowledge_access[];
int G8Bs::f4befb0(int i)
{
    if (i >= 0 && i < cnt) {
        int *p = data + (i >> 5);
        int m = ~(1 << (i & 0x1f));
        *p = *p & m;
        return 1;
    }
    ((G8Rd *)&g_res)->f5047d0(msg_invalid_spell_knowledge_access);
    return 0;
}
