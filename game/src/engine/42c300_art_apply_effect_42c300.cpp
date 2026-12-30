#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
extern G1DCmb g_5aa12c;
#define K (*(G1DAS *)&g_584ae8)
extern G1DRec400 g_5a8078[];
int G1DNode::f42c300(int aid, int idx)
{
    G1DArmyQ *a = (G1DArmyQ *)g_5aa12c.f485080(aid, 0x2f);
    if (a != 0) {
        G1DDef *d = h427b80(id);
        G1DCls4 *c = ((G1DCls4 *)g_5aa12c.n4d40)->f4efe80(PF(d, int, 16));
        if (c != 0) {
            K.f170 = PF(d, int, 16);
            int rf = g_rec_5a7d90[local_player_record_index].first;
            K.f194 = aid;
            K.f190 = rf;
            K.f198 = idx;
#ifdef __LP64__
            K.f1a4 = *lom_uword(lom_urow(a, idx), 0x20);
#else
            K.f1a4 = PF(a, int, (idx + 3) * 0x4c);
#endif
            K.f1a8 = fc;
            switch (c->wc) {
            case 3:
                K.f503040(1);
                K.f17c = K.f194;
                K.f180 = K.f194;
                K.f184 = K.f198;
                K.f4f07c0(&K.f170);
                K.f503040(0);
                return 1;
            case 0:
                K.f503040(2);
                return 1;
            case 1:
            case 2:
                K.f503040(3);
                return 1;
            case 4:
                K.f503040(4);
                return 1;
            }
        }
    }
    return 0;
}
