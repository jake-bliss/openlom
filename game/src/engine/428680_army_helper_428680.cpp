#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g1dnode.h"
#include "../../include/lom/g1crec.h"
#ifdef __LP64__
typedef unsigned G1CU;
typedef lom_iptr G1CP;
#else
typedef int G1CU;
typedef int G1CP;
#endif
struct R {
    int dummy;
};
R *__cdecl h427b80(int) __asm__("__Z12art_type_defi");
struct Self {
    void army_helper_428680(int a, int b);
};
void Self::army_helper_428680(int a, int b)
{
    G1DNode *n, *nx;
    for (n = PF(this, G1DNode *, 48); n; n = nx) {
        nx = n->next;
        if (n->f10 & 0x1f) {
            R *q = h427b80(n->id);
            n->art_node_run_script(a, b, G1C(q, G1CU, 0x34), G1C(q, G1CP, 0x38));
        }
    }
}
