#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/g1crec.h"
struct G1DS42c210 {
    char p[0x1c];
    char lom_gap_0[20]; G1DNode *head;
    void art_list_run_defend_modifiers(int a, int b);
};
void G1DS42c210::art_list_run_defend_modifiers(int a, int b)
{
    G1DNode *nx = ((G1DSelf *)this)->head;
    G1DNode *n;
    while (n = nx, n != 0) {
        nx = n->next;
        if ((n->f10 & 0x1f) != 0) {
            G1DDef *d = h427b80(n->id);
            n->art_node_run_script(a, b, G1C(d, unsigned, 0x64), (int *)G1C(d, lom_iptr, 0x68));
        }
    }
}
