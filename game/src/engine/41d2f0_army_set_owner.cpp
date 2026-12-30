extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"

#include "../../include/lom/uslot.h"
#include "../../include/lom/types/c_d2bw.h"
#include "../../include/lom/types/c_R1k.h"
#ifdef __LP64__
struct G12Sl {
    int unit_is_leader();
    int unit_set_leader_flag(int);
    int unit_set_heir_flag(int);
};
#endif
struct Tb {
    Entity *f4fbe60(Entity *, int) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei");
};
extern Rec1k g_rec_5a8078[];
struct ArmyQL : ArmyUnit {
    void f4164e0(int, int) __asm__("__ZN5ArmyH16army_remove_slotEii");
    int f4154a0() __asm__("__ZN5ArmyH16army_count_boatsEv");
    int f415430() __asm__("__ZN5ArmyH20army_count_championsEv");
    void f415c20(int *, int) __asm__("__ZN5ArmyV15army_sort_slotsEP2PTi");
};
struct CT : GameState {
    int army_set_owner(ArmyA *e, int no);
};
int CT::army_set_owner(ArmyA *e, int no)
{
    if (e->owner == no)
        return 1;
#ifdef __LP64__
    for (int i = 0; i < e->unit_count; i++) {
        G12Sl *s = (G12Sl *)lom_urow(e, i);
        if (s->unit_is_leader()) {
            s->unit_set_leader_flag(0);
            s->unit_set_heir_flag(1);
        }
    }
#else
    int i = 0;
    if (e->f4c > 0) {
        char *p = (char *)e + 0xd8;
        do {
            char *o = *(char **)p;
            if (o && (PF(o, char, 8) & 1)) {
                PF(o, int, 8) &= -2;
                o = *(char **)p;
                PF(o, int, 8) |= 2;
            }
            i++;
            p += 0x4c;
        } while (i < e->f4c);
    }
#endif
    if (g_rec_5a8078[local_player_record_index].state == 3) {
        int own = e->owner;
        int a0 = this->f6a8;
        ArmyQL *po;
        if (own == a0)
            po = (ArmyQL *)((char *)this + (2568));
        else if (own == this->fc84)
            po = (ArmyQL *)((char *)this + (4984));
        else
            po = 0;
        ArmyQL *pn;
        if (no == a0)
            pn = (ArmyQL *)((char *)this + (2568));
        else if (no == this->fc84)
            pn = (ArmyQL *)((char *)this + (4984));
        else
            pn = 0;
        Tb *tab = (Tb *)&g_state.map.table;
        if (po) {
            signed char c = e->army().f5ac;
            if (c >= 0 && c < po->unit_count) {
                Entity *x = tab->f4fbe60(0, 0);
                int found = 0;
                while (x) {
                    if (x != e && x->owner == e->owner && x->army().f5ac == e->army().f5ac) {
                        found = 1;
                        break;
                    }
                    x = tab->f4fbe60(x, 0);
                }
                if (!found) {
                    po->f4164e0(e->army().f5ac, found);
                    x = tab->f4fbe60(0, 0);
                    while (x) {
                        if (x->owner == po->owner && x != e) {
                            int ok = 0;
                            int j = 0;
                            int n = po->unit_count;
                            if (n > 0) {
                                int v = PF(x, int, 440);
                                char *q = (char *)po + (440);
                                do {
                                    int w = *(int *)q;
                                    if (v == w && w >= 0)
                                        goto F1;
                                    j++;
                                    q += (120);
                                } while (j < n);
                                goto D1;
                                F1:
                                x->army().f5ac = (char)j;
                                ok = 1;
                                D1:;
                            }
                            if (!ok)
                                x->army().f5ac = -1;
                        }
                        x = tab->f4fbe60(x, 0);
                    }
                }
            }
        }
        if (pn) {
            int a = pn->f4154a0();
            int b = pn->f415430();
            int cnt = pn->unit_count;
            if (cnt - a - b < 9 && cnt < 15) {
                pn->slots[cnt] = e->slots[0];
                pn->unit_count++;
                pn->f415c20(0, -1);
                Entity *x = tab->f4fbe60(0, 0);
                while (x) {
                    if (x->owner == pn->owner || x == e) {
                        int ok = 0;
                        int j = 0;
                        int n = pn->unit_count;
                        if (n > 0) {
                            int v = PF(x, int, 440);
                            char *q = (char *)pn + (440);
                            do {
                                int w = *(int *)q;
                                if (v == w && w >= 0)
                                    goto F2;
                                j++;
                                q += (120);
                            } while (j < n);
                            goto D2;
                            F2:
                            x->army().f5ac = (char)j;
                            ok = 1;
                            D2:;
                        }
                        if (!ok)
                            x->army().f5ac = -1;
                    }
                    x = tab->f4fbe60(x, 0);
                }
            } else
                e->army().f5ac = -1;
        }
    } else {
        if (e->owner == ((R1k *)g_5a7d90)[local_player_record_index].state && (PF(e, char, 96) & 0x20))
            ((D2Bw *)&((R1k *)g_5a7d90)[local_player_record_index])->bt_swap(e->id, -1);
    }
    lom_cst(8, &(e->owner),  (no));
    return 1;
}
