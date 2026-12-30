#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
extern int local_player_record_index;
extern int g_555150;
extern Rec1k g_rec_5a7d90[];
struct MapS {
    char p[0x18];
    char lom_gap_0[8]; int *nb;
    int step(int loc, int d) { return nb[loc * 8 + d]; }
    Entity *f4a8330(int loc, int cls) __asm__("__ZN3Map17loc_find_of_classEii");
};
struct Ent7 : Entity {
    MapS *map_get() __asm__("__ZN4G9Ct7map_getEv");
    int f420910(int loc, int dir) __asm__("__ZN4Self17army_can_step_dirEii");
    void f4193e0(int dir) __asm__("__ZN5ArmyH16army_turn_towardEi");
    void f421180() __asm__("__ZN5Ar42115army_begin_stepEv");
    void f41efa0(int st) __asm__("__ZN5Ent4114army_set_stateEi");
    int f420620() __asm__("__ZN6ArmySl17army_slot0_420620Ev");
    int f458170() __asm__("__Z16gate_state_not_7v");
};
extern Map g_5ae958;
struct Cand {
    int dir;
    int friends;
    int foes;
    int blocked;
    int dist;
    int turn;
};
struct Msg7 {
    int d[0x3b];
};
struct __attribute__((aligned(8))) ArmyAi {
    char p00[4];
    char lom_gap_0[4]; int target;
    char lom_gap_1[4]; char p08[0x14 - 8];
    char lom_gap_2[12]; unsigned flags;
    void f402200(Entity *a, int loc, int *fr, int *fo, int *bl) __asm__("__lom_abi_3f1e1d6a89");
    Entity *f402150(Entity *a, int id) __asm__("__lom_abi_2a35626292");
    int f4019f0(Entity *a, Entity *e, int dir) __asm__("__lom_abi_cd91729c9a");
    int army_step_toward(Ent7 *a, Entity *tgt, int bias, unsigned dir, int unused, int loc);
};
int ArmyAi::army_step_toward(Ent7 *a, Entity *tgt, int bias, unsigned dir, int unused, int loc)
{
    int fr, fo, bl;
    int k0, k1, k2;
    int i, j, m;
    f402200(a, a->location, &fr, &fo, &bl);
    if (tgt != 0 && loc == tgt->location) {
        f402200(a, loc, &k0, &k1, &k2);
        if (k1 + k0 > 1) {
            int best = 9999;
            j = -1;
            m = 9999;
            i = 0;
            do {
                int n = g_5ae958.loc_step(loc, i, a->army().f54);
                if (n != loc) {
                    f402200(a, loc, &k0, &k1, &k2);
                    int c = k1 + k0;
                    int dist = g_5ae958.chebyshev(a->location, n);
                    if (c < best || (c == best && dist < m)) {
                        best = c;
                        j = n;
                        m = dist;
                    }
                }
                i++;
            } while (i < 8);
            if (j >= 0) {
                loc = j;
                dir = g_5ae958.direction(a->location, j);
            }
        }
    }
    if (fo != 0 && (flags & 1) && ((ArmyUnit *)this)->army_helper_4022c0(a))
        return 1;
    if (fo != 0 && (flags & 0x400) && ((ArmyUnit *)this)->army_strike_403a90(a))
        return 1;
    if (fo != 0 && g_state.f47c9e0_u(a->owner)) {
        Ent7 *e = (Ent7 *)f402150(a, target);
        if (e != 0 && e->f420620() && !e->f458170() && ((ArmyUnit *)this)->army_helper_4022c0(a))
            return 1;
    }
    unsigned dl = dir - 1 & 7;
    unsigned dr = dir + 1 & 7;
    int nf = a->map_get()->step(a->location, dir);
    int nl = a->map_get()->step(a->location, dl);
    int nr = a->map_get()->step(a->location, dr);
    lom_iptr ef = LOM_P2I(a->map_get()->f4a8330(nf, 0));
    lom_iptr el = LOM_P2I(a->map_get()->f4a8330(nl, 0));
    Entity *er = a->map_get()->f4a8330(nr, 0);
    i = a->f420910(a->location, dir);
    k0 = a->f420910(a->location, dl);
    k1 = a->f420910(a->location, dr);
    if (a->flags & 4) {
        k2 = 1;
        i = 0;
        k0 = 0;
        k1 = 0;
    } else
        k2 = 0;
    Cand c[3];
    j = 0;
    if (i != 0 && ef == 0) {
        c[0].dir = dir;
        f402200(a, nf, &c[0].friends, &c[0].foes, &c[0].blocked);
        c[0].dist = g_5ae958.chebyshev(loc, nf);
        int t = a->army().facing() + dir & 7;
        if (t > 4)
            t = 8 - t;
        c[0].turn = t;
        j = 1;
    }
    if (k0 != 0 && el == 0) {
        c[j].dir = dl;
        f402200(a, nl, &c[j].friends, &c[j].foes, &c[j].blocked);
        c[j].dist = g_5ae958.chebyshev(loc, nl);
        int t = a->army().facing() + dl & 7;
        if (t > 4)
            t = 8 - t;
        c[j].turn = t;
        j++;
    }
    if (k1 != 0 && er == 0) {
        c[j].dir = dr;
        f402200(a, nr, &c[j].friends, &c[j].foes, &c[j].blocked);
        c[j].dist = g_5ae958.chebyshev(loc, nr);
        int t = a->army().facing() + dr & 7;
        if (t > 4)
            t = 8 - t;
        c[j].turn = t;
        j++;
    }
    if (j > 0) {
        nr = 0;
        m = -1;
        el = -1;
        if (j > 0) {
            unsigned f = flags;
            k2 = f & 8;
            ef = f & 0x10;
            nl = f & 0x20;
            Cand *p = c;
            do {
                int s = (bias - p->dist) * 0x100 + fo + fr - p->friends - p->foes;
                if ((f & 4) && fr != 0 && p->friends == 0)
                    s = 0;
                if (k2 && fo < p->foes)
                    s >>= 8;
                if (ef && bl < p->blocked)
                    s >>= 8;
                if (nl && bl != 0 && p->blocked == 0)
                    s >>= 8;
                if (s > el || m < 0) {
                    m = nr;
                    el = s;
                }
                nr++;
                p++;
            } while (nr < j);
        }
        a->army().f554 = 0;
        if (a->army().facing() != c[m].dir) {
            a->f4193e0(c[m].dir);
            return 1;
        }
        a->f421180();
        return 1;
    }
    if (i != 0 && ef != 0 && (LOM_I2P(Entity *, ef))->owner != a->owner) {
        if (f4019f0(a, LOM_I2P(Entity *, ef), dir)) {
            a->f41efa0(3);
            return 1;
        }
    } else if (k0 != 0 && el != 0 && (LOM_I2P(Entity *, el))->owner != a->owner) {
        if (f4019f0(a, LOM_I2P(Entity *, el), dl)) {
            a->f41efa0(3);
            return 1;
        }
    } else if (k1 != 0 && er != 0 && er->owner != a->owner) {
        if (f4019f0(a, er, dr)) {
            a->f41efa0(3);
            return 1;
        }
    } else {
        ((ArmyUnit *)this)->army_helper_401730(a);
        if ((a->flags & 0x80) && --a->army().f554 > 0)
            return 0;
        if (fo != 0 && ((ArmyUnit *)this)->army_helper_4022c0(a))
            return 1;
        if ((flags & 4) && fr != 0)
            return 0;
        lom_cst(8, &(a->flags),  (a->flags & 0xfffffffb | 2));
        a->army().f554 = g_555150;
        if (a->owner == g_rec_5a7d90[local_player_record_index].state || g_state.f47c9e0_u(a->owner)) {
            Msg7 g;
            g.d[0] = lom_cld(8, &(a->id));
            g.d[1] = -1;
            if (tgt != 0 && tgt->location == loc)
                g.d[1] = lom_cld(8, &(tgt->id));
            g.d[4] = lom_cld(8, &(a->location));
            g.d[5] = loc;
            g.d[6] = 0;
            g.d[7] = -1;
            g.d[2] = -1;
            int fl = 4;
            if (i != 0 || k0 != 0 || k1 != 0 || k2 != 0)
                fl = 0xc;
            g.d[8] = 0;
            g_state.f47c6e0_2(&g, fl);
        }
    }
    return 1;
}
