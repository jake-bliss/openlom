#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap21.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
struct G1DGs2 : GameState {
    int army_transfer_artifact_between_units(G1DArmyQ *a, int ai, G1DArmyQ *b, int bi, int key);
};
int G1DGs2::army_transfer_artifact_between_units(G1DArmyQ *a, int ai, G1DArmyQ *b, int bi, int key)
{LOM_UNSHIFTED("src/eng/4288e0_army_add_artifact_to_won_list.cpp: view unknown step: A:__ZN6G1DGs236army_transfer_artifact_between_unitsEP8G1DArmyQiS1_ii:t + 0x0 as T:G1DRec24@src/eng/4288e0_army_add_artifact_to_won_list.cpp"); LOM_UNSHIFTED("src/eng/4291a0_army_transfer_artifact_between_units.cpp: view unknown step: A:__ZN6G1DGs236army_transfer_artifact_between_unitsEP8G1DArmyQiS1_ii:0 + 0x0 as T:G1DSelf#b2187ff6"); LOM_UNSHIFTED("src/eng/4291a0_army_transfer_artifact_between_units.cpp: view unknown step: A:__ZN6G1DGs236army_transfer_artifact_between_unitsEP8G1DArmyQiS1_ii:2 + 0x0 as T:G1DSelf#b2187ff6");
    if (ai < 0 || ai >= PF(a, int, 152) || bi < 0 || bi >= PF(b, int, 152))
        return 0;
    G1DSelf *sa = (G1DSelf *)(USLOT(a, ai));
    G1DNode *n = sa->f428bf0(key);
    if (n == 0)
        return 0;
    if ((n->f10 & 0x1f) != 0) {
        sa->art_list_set_wielded(a->id, ai, n->fc, 0);
        n = sa->f428bf0(key);
        if (n == 0) {
            if (!a->f420560()) return 1;
            if (!(a->flags & 0x20)) return 1;
            if (a->owner != g_rec_5a7d90[local_player_record_index].first) return 1;
            if (a->id != g_rec_5a7d90[local_player_record_index].f52d160()) return 1;
            goto notify;
        }
    }
    sa->f428770(key);
    n->f10 |= 1 << (b->owner + 8);
    if (a->owner != b->owner)
        n->f10 = (1 << (a->owner + 8)) | n->f10;
    {
        G1DSelf *sb = (G1DSelf *)(USLOT(b, bi));
        sb->art_list_push_node(n);
        if (PF(h427b80(n->id), unsigned char, 32) & 0x10)
            sb->art_list_set_wielded(b->id, bi, n->fc, 1);
    }
    if (!a->f420560()) return 1;
    if (!(a->flags & 0x20)) return 1;
    if (a->owner != g_rec_5a7d90[local_player_record_index].first) return 1;
    if (a->id != g_rec_5a7d90[local_player_record_index].f52d160()) return 1;
notify:
    game_script_vm->f4d09a0(new_location_proc, LOM_GPAY(g_5a7be8), 0);
    return 1;
}
