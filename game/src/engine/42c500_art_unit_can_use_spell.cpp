#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap21.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/uslot.h"
extern G1DCmb g_5aa12c;
extern G1DRec400 g_5a8078[];
int G1DItem::art_unit_can_use_spell(int aid, int idx, int flag)
{LOM_UNSHIFTED("src/eng/42c500_art_unit_can_use_spell.cpp: view unknown step: V:__ZN7G1DItem22art_unit_can_use_spellEiii:a:56941@src/eng/42c500_art_unit_can_use_spell.cpp + 0x0 as A:__ZN5G12Sl7f529140Ev:t");
    if (art_unit_can_wield(aid, idx) != 0) {
        G1DArmyQ *a = (G1DArmyQ *)g_5aa12c.f485080(aid, 0x2f);
        if (a != 0 && idx >= 0 && idx < PF(a, int, 152)) {
            G1DCls4 *u = ((G1DSelf *)(USLOT(a, idx)))->f529180();
            G1DDef *d = h427b80(id);
            G1DCls4 *c = ((G1DCls4 *)g_5aa12c.n4d40)->f4efe80(PF(d, int, 16));
            d = h427b80(id);
            if ((PF(d, unsigned, 32) & 0x10000) != 0 && c != 0) {
                if (flag != 0) {
                    if (g_5a8078[local_player_record_index].first == 3) {
                        if ((PF(c, unsigned char, 0) & 1) == 0)
                            return 0;
                    } else if ((PF(c, unsigned char, 0) & 2) == 0)
                        return 0;
                }
                d = h427b80(id);
                if ((PF(d, unsigned, 32) & 0x80000) == 0 || cnt >= 1) {
                    d = h427b80(id);
                    if ((PF(d, unsigned, 32) & 0x60000) != 0) {
                        int t = 0;
                        d = h427b80(id);
                        if ((PF(d, unsigned, 32) & 0x20000) != 0) {
                            if (u == 0)
                                return 0;
                            t = lom_cld(8, &(u->w14));
                        }
                        d = h427b80(id);
                        if ((PF(d, unsigned, 32) & 0x40000) != 0)
                            t += extra;
                        if (t < c->w18)
                            return 0;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}
