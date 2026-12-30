#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/c_g8bs.h"
#endif
#define D5PUSH(vm, X) \
    do { \
        ScriptValue v_; \
        v_.tag = 1; \
        v_.i = (X); \
        if ((vm)->sp != 0) { \
            ScriptValue *s_ = (vm)->stack; \
            int n_ = (vm)->sp - 1; \
            (vm)->sp = n_; \
            s_[n_] = v_; \
        } else { \
            (vm)->throw_error(3); \
        } \
    } while (0)
struct D5Vo {
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual int owner_idx();
};
struct __attribute__((aligned(8))) D5Pl {
    char p00[0x34];
    char lom_gap_0[52]; char b34[1];
    void player_inc_contact_count(int o) __asm__("__ZN4G8Tn24player_inc_contact_countEi");
    int player_get_contact_count(int o) __asm__("__ZN4G8Tn24player_get_contact_countEi");
};
struct D5Sk {
    void player_intel_add_clamped(int a, int b, int c) __asm__("__ZN5G7Att24player_intel_add_clampedEiii");
};
struct __attribute__((aligned(8))) D5Pa {
    char p00[0x18];
    D5Sk b18;
    char p19[0x5f];
    int f78;
    char lom_gap_0[4]; G8Bs b7c;
};
struct D5Nd {
    char p00[0x10];
    unsigned f10;
    D5Nd *f14;
};
struct __attribute__((aligned(8))) D5E {
    char p00[0x48];
    char lom_gap_0[72]; int f48;
    char lom_gap_1[4]; int f4c;
    void f507b00(int a) __asm__("__ZN6G11Own31army_reveal_artifacts_to_playerEi");
};
struct D5Ls {
    D5E *f4fbed0(D5E *p) __asm__("__ZN5G10Ls22entity_table_next_armyEP5G10Fe");
};
struct D5Gm {
    char p00[0x5068];
    char pl[1];
    D5E *f485080(int id, int k) __asm__("__ZN9GameState11lookup_armyEii");
    D5Vo *f482ac0(int id, int k);
};
extern D5Gm g_5aa12c;
extern D5Ls map_entity_table;
extern int spell_count;
extern GameScript *game_script_vm;
extern int army_thief_resolve_proc, army_thief_resolve_proc_data;
static D5Pl *D5PL(void *g, int i)
{
    if (i < 0 || i >= 0x10)
        return 0;
    return (D5Pl *)((char *)g + ((lom_ix(i * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256));
}
static D5Pa *D5PA(D5Pl *pl, int i)
{
    if (i < 0 || i >= 0x10)
        return 0;
    return (D5Pa *)((char *)pl + ((lom_ix(i * 0x88) - 0) / 136 * 152 + 0) + (3440));
}
struct D5Th {
    int army_apply_thief_result(int *m);
    D5E *f485080(int id, int k) __asm__("__ZN9GameState11lookup_armyEii");
    D5Vo *f482ac0(int id, int k) __asm__("__ZN9GameState4findEii");
};
int D5Th::army_apply_thief_result(int *m)
{
    int mode = (LOM_UNSHIFTED("src/eng/507b60_army_apply_thief_result.cpp:105: []: object of unknown layout"), m[3]);
    if (mode == 1) {
        if ((LOM_UNSHIFTED("src/eng/507b60_army_apply_thief_result.cpp:107: []: object of unknown layout"), m[4]) == 4) {
            D5E *a = g_5aa12c.f485080(m[0], 0x2f);
            if (a != 0)
                a->f507b00((LOM_UNSHIFTED("src/eng/507b60_army_apply_thief_result.cpp:110: []: object of unknown layout"), m[1]));
            D5Vo *o = f482ac0((LOM_UNSHIFTED("src/eng/507b60_army_apply_thief_result.cpp:111: []: object of unknown layout"), m[1]), 3);
            f485080((LOM_UNSHIFTED("src/eng/507b60_army_apply_thief_result.cpp:112: []: object of unknown layout"), m[1]), 0x2f);
            int cnt = spell_count;
            if (o != 0) {
                D5Pl *pa = D5PL(this, a->f48);
                D5Pl *pb = D5PL(this, o->owner_idx());
                if (pa != 0 && pb != 0) {
                    pa->player_inc_contact_count(o->owner_idx());
                    pb->player_inc_contact_count(a->f48);
                    D5Pa *blk = D5PA(pa, o->owner_idx());
                    int i;
                    if (blk != 0) {
                        for (i = 0; i < cnt; i++) {
                            if (((G8Bs *)pb->b34)->f4beef0(i) != 0) {
                                if (blk->b7c.f4beef0(i) == 0)
                                    blk->b7c.f4bef40(i);
                            }
                        }
                        for (i = 0; i <= 4; i++)
                            blk->b18.player_intel_add_clamped(i, 100, 100);
                        blk->f78 = 0;
                    }
                    D5E *e = map_entity_table.f4fbed0(0);
                    while (e != 0) {
                        D5E *nx = map_entity_table.f4fbed0(e);
                        int k;
                        for (k = 0; k < a->f4c; k++) {
#ifdef __LP64__
                            D5Nd *nd = (D5Nd *)*lom_uref(lom_urow(e, k), 0x1c);
#else
                            D5Nd *nd = *(D5Nd **)((char *)e + 0xe0 + k * 0x4c);
#endif
                            for (; nd != 0; nd = nd->f14) {
                                unsigned bit = 1 << ((char)a->f48 + 8 & 0x1f);
                                char c = o->owner_idx();
                                unsigned fl = nd->f10;
                                if ((fl & 1 << (c + 8 & 0x1f)) != 0 && (fl & bit) == 0)
                                    nd->f10 = bit | fl;
                            }
                        }
                        e = nx;
                    }
                    unsigned char *fp = (unsigned char *)this + (38176);
                    D5Pa *bq = D5PA(pb, 0);
                    for (i = 0; i < 0x10; i++) {
                        if (i != a->f48 && i != o->owner_idx() && (*fp & 1) != 0 && i != 0xf) {
                            int r = pb->player_get_contact_count(i);
                            int j = 0;
                            if (r > 0)
                                pa->player_inc_contact_count(i);
#ifdef __LP64__
                            D5Pa *x = D5PA(pa, i);
                            D5Pa *y = D5PA(pb, i);
#else
                            D5Pa *x = (i < 0 || i >= 0x10) ? (D5Pa *)0 : (D5Pa *)((char *)pa + ((char *)bq - (char *)pb));
                            D5Pa *y = (i < 0 || i >= 0x10) ? (D5Pa *)0 : bq;
#endif
                            if (x != 0 && y != 0 && cnt > 0) {
                                do {
                                    if (y->b7c.f4beef0(j) != 0) {
                                        if (x->b7c.f4beef0(j) == 0)
                                            x->b7c.f4bef40(j);
                                    }
                                    j++;
                                } while (j < cnt);
                            }
                        }
                        fp += (8384);
                        bq = (D5Pa *)((char *)bq + 0x88);
                    }
                }
            }
        }
    } else if (mode == 3) {
        if ((LOM_UNSHIFTED("src/eng/507b60_army_apply_thief_result.cpp:185: []: object of unknown layout"), m[4]) == -2) {
            D5E *a = g_5aa12c.f485080((LOM_UNSHIFTED("src/eng/507b60_army_apply_thief_result.cpp:186: []: object of unknown layout"), m[1]), 0x2f);
            if (a != 0)
                *((char *)a + (2396)) += 1;
        }
    } else if (mode == 4) {
        if ((LOM_UNSHIFTED("src/eng/507b60_army_apply_thief_result.cpp:191: []: object of unknown layout"), m[4]) == -2) {
            D5E *a = g_5aa12c.f485080((LOM_UNSHIFTED("src/eng/507b60_army_apply_thief_result.cpp:192: []: object of unknown layout"), m[1]), 0x2f);
            if (a != 0)
                *((char *)a + (2396)) += 1;
        }
    }
    GameScript *vm;
    int q;
    for (q = 0; q < 5; q++) {
        vm = game_script_vm;
        D5PUSH(vm, m[q]);
    }
    game_script_vm->exec_value(army_thief_resolve_proc, LOM_GPAY(army_thief_resolve_proc_data));
    return 1;
}
