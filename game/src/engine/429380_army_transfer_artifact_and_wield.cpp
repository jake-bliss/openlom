#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap21.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
struct G1DGs3 : GameState {
    int army_transfer_artifact_and_wield(int a, int ai, int b, int bi, int key);
};
int G1DGs3::army_transfer_artifact_and_wield(int ida, int ai, int idb, int bi, int key)
{LOM_UNSHIFTED("src/eng/429380_army_transfer_artifact_and_wield.cpp: view unknown step: V:__ZN6G1DGs332army_transfer_artifact_and_wieldEiiiii:a:57057@src/eng/429380_army_transfer_artifact_and_wield.cpp + 0x0 as T:G1DSelf#b2187ff6"); LOM_UNSHIFTED("src/eng/429380_army_transfer_artifact_and_wield.cpp: view unknown step: V:__ZN6G1DGs332army_transfer_artifact_and_wieldEiiiii:b:57145@src/eng/429380_army_transfer_artifact_and_wield.cpp + 0x0 as T:G1DSelf#b2187ff6");
    G1DArmyQ *a = (G1DArmyQ *)lookup_army(ida, 0x2f);
    if (a == 0)
        return 0;
    G1DArmyQ *b = (G1DArmyQ *)lookup_army(idb, 0x2f);
    if (b == 0 || ai < 0 || ai >= PF(a, int, 152) || bi < 0 || bi >= PF(b, int, 152))
        return 0;
    G1DSelf *sa = (G1DSelf *)(USLOT(a, ai));
    G1DNode *n = sa->f428bf0(key);
    if (n == 0)
        return 0;
    if ((n->f10 & 0x1f) != 0) {
        sa->art_list_set_wielded(a->id, ai, n->fc, 0);
        n = sa->f428bf0(key);
        if (n == 0) {
            int ri = local_player_record_index;
            if (a->f420560() && (a->flags & 0x20) && a->owner == g_rec_5a7d90[local_player_record_index].first &&
                a->id == ((G1DRec400 *)((char *)g_rec_5a7d90 + local_player_record_index * 0x400))->f52d160())
                goto notify;
            return 1;
        }
    }
    sa->f428770(key);
    n->f10 |= 1 << (b->owner + 8);
    {
        G1DSelf *sb = (G1DSelf *)(USLOT(b, bi));
        sb->art_list_push_node(n);
        sb->art_list_set_wielded(b->id, bi, n->fc, 1);
    }
    if (a->f420560() && (a->flags & 0x20) && a->owner == g_rec_5a7d90[local_player_record_index].first &&
        a->id == ((G1DRec400 *)((char *)g_rec_5a7d90 + local_player_record_index * 0x400))->f52d160()) {
notify:
        game_script_vm->f4d09a0(new_location_proc, LOM_GPAY(g_5a7be8), 0);
    }
    return 1;
}
