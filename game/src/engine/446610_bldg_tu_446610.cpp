#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g8bs.h"
struct Tab {
    char *find(int) __asm__("__ZN1T12cls4_get_recEi");
};
extern Tab spell_table;
struct Self : Entity {
    int bldg_tu_446610();
};
int Self::bldg_tu_446610()
{LOM_UNSHIFTED("src/eng/417930_army_tu_417930.cpp: view parted flow: T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp + 0x0 as A:__ZN4Self14bldg_tu_446610Ev:t");
    if (PF(this, int, 176) == 0xe && PF(this, int, 264) >= 0 && PF(this, int, 272) > 0) {
        lom_iptr o = LOM_LINKINT(get_link());
        char *pl;
        if (o < 0 || o >= 16)
            pl = 0;
        else
            pl = (char *)&g_state.players[o];
        char *r = spell_table.find(PF(this, int, 264));
        if (r == 0 || pl == 0) {
            lom_cst(8, &(PF(this, int, 264)),  (-1));
            lom_cst(8, &(PF(this, int, 272)),  (0));
        } else {
            G8Bs *s = (G8Bs *)(pl + (104));
            if (s->f4beef0(PF(this, int, 264)) == 0 && PF(this, int, 272) >= PF(r, int, 92)) {
                s->f4bef40(PF(this, int, 264));
                lom_cst(8, &(PF(this, int, 272)),  (0));
                return 1;
            }
        }
    }
    return 0;
}
