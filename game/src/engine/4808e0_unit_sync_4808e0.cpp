extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char game_script_vm[], army_changed_proc[], g_5a7bf8[], g_5a9ddc[], g_5aa12c[];
#include "../../include/lom/lp64.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
struct E2Uv {
    void f4d09a0(int a, lom_svpay b, int c) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
};
struct E2Ob {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    void f41ae90() __asm__("__ZN5ArmyZ14army_tu_41ae90Ev");
    void f420630() __asm__("__ZN5ArmyH18army_eval_strengthEv");
    void f422d90() __asm__("__ZN5ArmyU14army_tu_422d90Ev");
    int f414d00(int *p) __asm__("__ZN5ArmyH14army_tu_414d00EPc");
    int f414e50(int a, int *o) __asm__("__ZN5ArmyT16army_split_unitsEjPi");
    void f415c20(int *p, int z) __asm__("__ZN5ArmyV15army_sort_slotsEP2PTi");
    void f426b40(int *p) __asm__("__ZN8G1CArmyC7f426b40EPc");
    int path_pool_store(int *p) __asm__("__ZN7G1CRuns15path_pool_storeEP9G1CRunRec");
    void path_pool_release_path(int *p) __asm__("__ZN7G1CRuns22path_pool_release_pathEPi");
    void f4a6dd0(int *p, int a, int b) __asm__("__ZN3Map11move_entityEP6Entityii");
    int f4a7d50(int *p, int a) __asm__("__ZN3Map13insert_entityEP6Entityi");
    void f4ba8d0(int *p) __asm__("__ZN4G8Ev7f4ba8d0El");
    void f4bb140(int *p) __asm__("__ZN4G8Tn7f4bb140EPv");
    void army_send_prisoner_and_escort(int a, int b) __asm__("__lom_abi_ba147ae08d");
    void army_make_prisoner_of(E2Ob *p) __asm__("__ZN5G8Ent21army_make_prisoner_ofEPc");
    void f410af0(int a) __asm__("__ZN1S1fEj$f0ece2e6");
    void army_set_held_prisoner(E2Ob *p) __asm__("__ZN5G8Ent22army_set_held_prisonerEPc");
    int army_has_prisoners() __asm__("__ZN5G8Ent18army_has_prisonersEv");
    int f4c1c90(unsigned a) __asm__("__ZN5G8Ent7f4c1c90Ej");
    int f4c1d30() __asm__("__ZN5G8Ent7f4c1d30Ev");
    void army_release_prisoners() __asm__("__ZN5G8Ent22army_release_prisonersEv");
    int f506340() __asm__("__ZN5G11Cm16army_can_stealthEv");
    void f52bb10(int a, int b) __asm__("__ZN4D2Bw7bt_swapEii");
    void f52ff40(int *p) __asm__("__ZN4D2Zk8sq_focusEP4D2Uf");
};
struct E2Pk { int a[0x3b]; };
struct E2Cl : GameState {
    int unit_sync(int *q);
};
#define E2SLOT ((E2Ob *)((char *)g_5a7d90 + local_player_record_index * 0x400))
int E2Cl::unit_sync(int *q)
{
    E2Pk L = *(E2Pk *)q;
    int *l = L.a;
    unsigned char *ab = (unsigned char *)l + 0x24;
    int loc = -1;
    int i = 0;
    if (0 < l[3]) {
        do {
            if ((i & 1) != 0)
                ab[i] = *((unsigned char *)q + (i >> 1) + 0x24) >> 4;
            else
                ab[i] = *((unsigned char *)q + (i >> 1) + 0x24) & 0xf;
            i++;
        } while (i < l[3]);
    }
    int *p = lookup_army_2(l[0], 0x2f);
    if (p == 0)
        return 0;
    *(int *)(g_5aa12c + (31508)) = 1;
#ifdef __LP64__
lom_dbg_tn("mvw", 4, 0, 0, 0);
#endif
    int *tp;
    if (p[(36)] < 0 || p[(36)] >= 0x10)
        tp = 0;
    else
        tp = (int *)((char *)this + ((lom_ix(p[(36)] * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256));
    unsigned fl = p[(24)];
    unsigned fv = fl & 0xffc43f37;
    lom_cst(8, &(p[(24)]),  (fv));
    lom_cst(8, &(p[(24)]),  (((l[6] & 0x3bc0c8) | fv) & 0xfffbeffd));
    if (p[(546)] >= 0)
        ((E2Ob *)((char *)this + (31520)))->path_pool_release_path(p + (546));
    if ((p[(24)] & 0x8000) != 0)
        ((E2Ob *)p)->f426b40(l);
    p[(551)] = l[5];
    if (l[8] == 0)
        p[(552)] = l[1];
    else
        p[(552)] = -1;
    if (p[(553)] >= 0 && p[(553)] != l[7] && tp != 0)
        ((E2Ob *)tp)->f4bb140(p);
    p[(553)] = l[7];
    if (l[3] < 1) {
        if (l[7] >= 0 && tp != 0)
            ((E2Ob *)tp)->f4bb140(p);
        return 0;
    }
    int *a2 = find_2(l[0], 2);
    int *a3 = find_2(l[0], 3);
    int *a1 = find_2(l[0], 1);
    int sv;
    if (p[(36)] == *(int *)((char *)g_5a7d90 + local_player_record_index * 0x400) && (p[(24)] & 0x20) != 0)
        sv = lom_cld(8, &(p[(20)]));
    else
        sv = -1;
    int r;
    if (a2 == 0) {
        if (a3 == 0) {
            if (a1 != 0) {
                lom_cst(8, &(a1[(44)]),  (0));
                lom_cst(8, &(p[(24)]),  (p[(24)] & 0xfeffffff));
                r = ((E2Ob *)((char *)this + (29616)))->f4a7d50(p, a1[(14)]);
                if (p[(594)] != -1) {
                    int *o = find_2(p[(594)], 0);
                    if (o != 0)
                        lom_cst(8, &(o[(592)]),  (r));
                }
            }
        } else {
            lom_cst(8, &(p[(24)]),  (p[(24)] & 0xffbfffff));
            r = ((E2Ob *)((char *)this + (29616)))->f4a7d50(p, a3[(14)]);
            if (p[(594)] != -1) {
                int *o = find_2(p[(594)], 0);
                if (o != 0)
                    lom_cst(8, &(o[(592)]),  (r));
            }
            lom_cst(8, &(a3[(34)]),  (0));
        }
    } else {
        lom_cst(8, &(p[(24)]),  (p[(24)] & 0xff7fffff));
        r = ((E2Ob *)((char *)this + (29616)))->f4a7d50(p, a2[(14)]);
        if (p[(594)] != -1) {
            int *o = find_2(p[(594)], 0);
            if (o != 0)
                lom_cst(8, &(o[(592)]),  (r));
        }
        lom_cst(8, &(a2[(36)]),  (0));
    }
    int lf = ((E2Ob *)p)->army_has_prisoners();
    if (((E2Ob *)p)->f414d00(l) != 0) {
        if (((E2Ob *)p)->f414e50(l[2], &loc) == 0) {
            ((E2Ob *)p)->v11();
        } else {
            ((E2Ob *)p)->f415c20(0, -1);
            if (((E2Ob *)p)->f506340() == 0) {
                p[(600)] = 0;
                lom_cst(8, &(p[(24)]),  (p[(24)] & 0xdfffffff));
            }
            int *n = lookup_army_2(loc, 0x2f);
            if (n != 0) {
                ((E2Ob *)n)->f415c20(0, -1);
                if (n != 0) {
                    if (((E2Ob *)p)->f506340() == 0) {
                        n[(600)] = 0;
                        lom_cst(8, &(n[(24)]),  (n[(24)] & 0xdfffffff));
                    }
                }
            }
            if (a2 == 0) {
                if (a3 == 0) {
                    if (a1 != 0) {
                        lom_cst(8, &(a1[(44)]),  (0));
                        if (n != 0) {
                            lom_cst(8, &(n[(24)]),  (n[(24)] | 0x1000000));
                            ((E2Ob *)n)->f422d90();
                            lom_cst(8, &(n[(20)]),  (lom_cld(8, &(a1[(20)]))));
                            loc = lom_cld(8, &(a1[(20)]));
                        }
                        lom_cst(8, &(a1[(44)]),  ((long)n));
                    }
                } else {
                    lom_cst(8, &(a3[(34)]),  (0));
                    if (n != 0) {
                        lom_cst(8, &(n[(24)]),  (n[(24)] | 0x400000));
                        ((E2Ob *)n)->f422d90();
                        lom_cst(8, &(n[(20)]),  (lom_cld(8, &(a3[(20)]))));
                        loc = lom_cld(8, &(a3[(20)]));
                    }
                    lom_cst(8, &(a3[(34)]),  ((long)n));
                }
            } else {
                lom_cst(8, &(a2[(36)]),  (0));
                if (n != 0) {
                    ((E2Ob *)n)->f422d90();
                    lom_cst(8, &(n[(24)]),  (n[(24)] | 0x800000));
                    lom_cst(8, &(n[(20)]),  (lom_cld(8, &(a2[(20)]))));
                    loc = lom_cld(8, &(a2[(20)]));
                }
                lom_cst(8, &(a2[(36)]),  ((long)n));
            }
        }
    }
    if (p[(14)] != l[4])
        ((E2Ob *)(g_5aa12c + (29616)))->f4a6dd0(p, p[(14)], l[4]);
    lom_cst(8, &(p[(546)]),  (((E2Ob *)((char *)this + (31520)))->path_pool_store(l)));
    lom_cst(8, &(p[(44)]),  (0));
    lom_cst(8, &(p[(24)]),  (p[(24)] | 0x10));
    ((E2Ob *)p)->f41ae90();
    if (l[8] != 0) {
        int *n = lookup_army_2(l[1], 0x2f);
        if (n != 0) {
            if (((E2Ob *)n)->f4c1c90(l[8]) == 0) {
                if (((E2Ob *)n)->f414e50(l[8], &loc) != 0)
                    ((E2Ob *)g_5aa12c)->army_send_prisoner_and_escort(n[(20)], p[(20)]);
            } else {
                ((E2Ob *)g_5aa12c)->army_send_prisoner_and_escort(n[(20)], p[(20)]);
            }
        }
        goto L42;
    }
    if (lf == 0 || loc == -1)
        goto L42;
    {
        int *e = lookup_army_2(p[(594)], 0x2f);
        ((E2Ob *)p)->army_release_prisoners();
        ((E2Ob *)p)->f420630();
        int *m = lookup_army_2(loc, 0x2f);
        if (m != 0) {
            ((E2Ob *)m)->army_release_prisoners();
            ((E2Ob *)m)->f420630();
        }
        if (e == 0)
            goto L42;
        if (m == 0) {
            ((E2Ob *)e)->army_make_prisoner_of((E2Ob *)p);
            ((E2Ob *)e)->f410af0(-1);
            m = p;
        } else {
            if (((E2Ob *)m)->f4c1d30() != 0) {
                ((E2Ob *)e)->army_make_prisoner_of((E2Ob *)p);
                ((E2Ob *)e)->f410af0(-1);
                m = p;
            } else {
                ((E2Ob *)e)->army_make_prisoner_of((E2Ob *)m);
                ((E2Ob *)e)->f410af0(-1);
            }
        }
        ((E2Ob *)m)->army_set_held_prisoner((E2Ob *)e);
    }
L42:
    if (p[(20)] != l[0] && (p[(24)] & 0x8000) != 0) {
        int *n = lookup_army_2(l[1], 0x2f);
        if (n != 0 && (n[(24)] & 0x8000) != 0 && n[(552)] == l[0])
            n[(552)] = lom_cld(8, &(p[(20)]));
    }
    *(int *)(g_5aa12c + (31508)) = 1;
#ifdef __LP64__
lom_dbg_tn("mvw", 4, 0, 0, 0);
#endif
    if (sv >= 0)
        E2SLOT->f52bb10(sv, p[( 20 )]);
    ((E2Ob *)g_5a9ddc)->f4ba8d0(p);
    E2SLOT->f52ff40(p);
    if (p[(36)] == local_player_record_index)
        (*(E2Uv **)game_script_vm)->f4d09a0(*(int *)army_changed_proc, LOM_GPAY(g_5a7bf8), 0);
    lom_cst(8, &(p[(16)]),  (0));
    return 1;
}
