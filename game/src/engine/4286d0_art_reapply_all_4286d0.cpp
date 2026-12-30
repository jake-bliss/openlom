#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/g1crec.h"
struct G1DS2 {
    char p[0x1c];
    char lom_gap_0[20]; G1DNode *head;
    void art_reapply_all_4286d0(int a, int b);
};
void G1DS2::art_reapply_all_4286d0(int a, int b)
{
    G1DNode *n, *nx;
    for (n = ((G1DSelf *)this)->head; n; n = nx) {
        nx = n->next;
        if (n->f10 & 0x1f) {
            G1DDef *d = h427b80(n->id);
            n->art_node_run_script(a, b, G1C(d, unsigned, 0x3c), (int *)G1C(d, lom_iptr, 0x40));
        }
    }
}
