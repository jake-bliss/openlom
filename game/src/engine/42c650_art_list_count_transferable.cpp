#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
struct G1DS42c650 {
    char p[0x1c];
    char lom_gap_0[20]; G1DNode *head;
    int art_list_count_transferable();
};
int G1DS42c650::art_list_count_transferable()
{
    int n = 0;
    for (G1DNode *p = ((G1DSelf *)this)->head; p != 0; p = p->next)
        if ((PF(h427b80(p->id), unsigned char, 32) & 0x10) == 0)
            n++;
    return n;
}
