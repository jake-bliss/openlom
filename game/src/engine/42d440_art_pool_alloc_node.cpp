#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/node_view.h"
struct G1DNodeObj {
    int w[LOM_SZ(6, 8)];
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    G1DNodeObj() __asm__("__ZN8G1CNodeTC1Ev");
};
#ifdef __LP64__
static_assert(sizeof(G1DNodeObj) == sizeof(V42d440), "node size");
#endif
struct G1DPool {
    G1DNodeObj *freeList;
    G1DNodeObj *art_pool_alloc_node();
};
G1DNodeObj *G1DPool::art_pool_alloc_node()
{
    G1DNodeObj *n = freeList;
    if (n == 0)
        return new G1DNodeObj;
#ifdef __LP64__
    LOM_IWSELF(V42d440, self, n);
    freeList = (G1DNodeObj *)lom_cwat<(8)>((char *)lom_civ(self) + (24), (8));
    lom_cwat<(8)>((char *)lom_civ(self) + (24), (8)) = 0;
#else
    freeList = (G1DNodeObj *)n->w[5];
    n->w[5] = 0;
#endif
    return n;
}
