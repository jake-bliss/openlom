#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/sound_manager.h"
struct G3FEnt : Entity {
    void f44ea50(int) __asm__("__ZN4Self22city_annexes_set_ownerEi");
    void f4225a0(Entity *, int) __asm__("__ZN2Ar15army_enter_siteEPS_i");
};
struct G3FRec {
    int s;
    char pad[0x3fc];
    void f52bb10(int, int) __asm__("__ZN4D2Bw7bt_swapEii");
};
extern G3FRec g_rec_5a7d90[];
extern SoundManager g_585408;
int __stdcall combat_pair_entities(G3FEnt *a, G3FEnt *b, int c)
{
    if (a == 0 || b == 0)
        return 0;
    g_585408.f1398 = lom_cld(8, &(b->id));
    g_585408.sound_stop_owner_channels();
    int r = g_rec_5a7d90[local_player_record_index].s;
    if (LOM_LINKIDX(a->get_link()) == r) {
        r = g_rec_5a7d90[local_player_record_index].s;
        if (LOM_LINKIDX(b->get_link()) != r && (a->flags & 2) != 0)
            g_rec_5a7d90[local_player_record_index].f52bb10(a->id, -1);
    }
    if (c != 0) {
        a->f44ea50(b->owner);
        b->f4225a0(a, 1);
        return 1;
    }
    b->f4225a0(a, 0);
    return 1;
}
