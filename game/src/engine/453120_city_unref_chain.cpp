#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_ChainNode.h"
struct ChainOwner {
    char p[0x348];
    char lom_gap_0[704]; ChainNode *chain;
};
extern ChainNode *city_mod_pool;
void __cdecl city_unref_chain(ChainOwner *o)
{
    ChainNode *prev = 0;
    if (o == 0)
        return;
    ChainNode *n = o->chain;
    while (n != 0) {
        n->refs--;
        if (n->refs <= 0) {
            ChainNode *nx = n->next;
            if (prev == 0)
                o->chain = nx;
            else
                prev->next = nx;
            n->next = 0;
            n->next = city_mod_pool;
            city_mod_pool = n;
            n = prev == 0 ? o->chain : prev->next;
        } else {
            prev = n;
            n = n->next;
        }
    }
}
