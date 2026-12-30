#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap21.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
struct G1DQ {
    int key, idx, a, b;
};
#ifdef __LP64__
#else
Entity *__stdcall f485080(int id, int mask);
#endif
int __stdcall art_toggle_checked_429810(G1DQ *q)
{LOM_UNSHIFTED("src/eng/429810_art_toggle_checked_429810.cpp: view unknown step: V:__Z25art_toggle_checked_429810P4G1DQ:fa:56981@src/eng/429810_art_toggle_checked_429810.cpp + 0x0 as T:G1DSelf#b2187ff6");
#ifdef __LP64__
    G1DFA *fa = (G1DFA *)g_state.lookup_army(q->key, 0x2f);
#else
    G1DFA *fa = (G1DFA *)f485080(q->key, 0x2f);
#endif
    if (fa == 0)
        return 0;
    if (q->idx < 0 || q->idx >= fa->cnt)
        return 0;
    G1DSelf *s = (G1DSelf *)(USLOT(fa, q->idx));
    if (s->art_list_set_wielded(q->key, q->idx, q->a, q->b) == 0)
        return 0;
    if (PF(fa, unsigned char, 96) & 0x20) {
        if (PF(fa, int, 144) == *lom_i2p<int *>((local_player_record_index << 10) + lom_p2i(&g_5a7d90)))
            game_script_vm->f4d09a0(new_location_proc, LOM_GPAY(g_5a7be8), 0);
    }
    return 1;
}
