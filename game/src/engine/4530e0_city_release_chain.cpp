#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_ChainNode.h"
struct ChainOwner {
    char p[0x348];
    char lom_gap_0[704]; ChainNode *chain;
};
extern ChainNode *city_mod_pool;
void __cdecl city_release_chain(ChainOwner *o)
{
    if (o != 0) {
        ChainNode *h = o->chain;
        if (h != 0) {
            ChainNode *t = h;
            while (t->next != 0)
                t = t->next;
            t->next = city_mod_pool;
            city_mod_pool = h;
        }
        o->chain = 0;
    }
}
