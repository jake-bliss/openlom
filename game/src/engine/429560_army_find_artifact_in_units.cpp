#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
G1DNode *G1DFA::army_find_artifact_in_units(int key, int *out)
{
    int i = 0;
    if (cnt > 0) {
        G1DSelf *t = s;
        for (;;) {
            G1DNode *r = t->art_list_find_by_key(key);
            if (r != 0) {
                *out = i;
                return r;
            }
            i++;
#ifdef __LP64__
            t = (G1DSelf *)lom_slot4c_nextp((char *)t);
#else
            t = (G1DSelf *)((char *)t + 0x4c);
#endif
            if (i >= cnt)
                break;
        }
    }
    *out = -1;
    return 0;
}
