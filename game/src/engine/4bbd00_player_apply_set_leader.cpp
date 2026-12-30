#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/save_load.h"
#include "../../include/lom/lp64.h"
struct E2Gs4bbd00 : E2Gf {
    E2Pl *pl_at(int i);
    int player_apply_set_leader(int *p);
};
inline E2Pl *E2Gs4bbd00::pl_at(int i)
{
    if (i < 0 || i >= 16)
        return 0;
    return (E2Pl *)((char *)this + ((lom_ix(i * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256));
}
int E2Gs4bbd00::player_apply_set_leader(int *p)
{LOM_UNSHIFTED("src/eng/4bbd00_player_apply_set_leader.cpp: view unknown step: P:339915@68 + 0xc4 as T:E2Sl#dd092c43"); LOM_UNSHIFTED("src/eng/4bbd00_player_apply_set_leader.cpp: view unknown step: P:339916@68 + 0xc4 as T:E2Sl#dd092c43");
    int *pp = p;
    E2En *a = (E2En *)f482ac0(*pp, 0);
    E2Bd *c = (E2Bd *)f482ac0(*pp, 3);
    int owner;
    if (a == 0 && c == 0)
        return 0;
    if (a == 0) {
        owner = c->v15();
    } else {
        if ((LOM_UNSHIFTED("src/eng/4bbd00_player_apply_set_leader.cpp:24: []: object of unknown layout"), pp[1]) < 0)
            return 0;
        if ((LOM_UNSHIFTED("src/eng/4bbd00_player_apply_set_leader.cpp:26: []: object of unknown layout"), pp[1]) >= a->n)
            return 0;
        owner = a->v15();
    }
    E2Pl *pl = pl_at(owner);
    if (pl != 0) {
    int idx;
    LOM_SLOT_DECL(p)
    pl->f4bbb70(LOM_SLOT_ADDR(p), &idx);
    E2En *a2 = (E2En *)f482ac0(LOM_SLOT(p), 0);
    E2Sl *s;
    if (a2 != 0) {
        s = &a2->sl[idx];
        s->unit_set_leader_flag(0);
    } else {
        E2Bd *c2 = (E2Bd *)f482ac0(LOM_SLOT(p), 3);
        if (c2 != 0) {
            s = &c2->ct->sl[c2->ct->n];
            s->unit_set_leader_flag(0);
        }
    }
    E2Sl *t;
    if (a != 0)
        t = &a->sl[(LOM_UNSHIFTED("src/eng/4bbd00_player_apply_set_leader.cpp:49: []: object of unknown layout"), pp[1])];
    else
        t = &c->ct->sl[c->ct->n];
    if (t->unit_set_leader_flag(1) != 0) {
        pl->f4bdad0(t);
        return 1;
    }
    }
    return 0;
}
