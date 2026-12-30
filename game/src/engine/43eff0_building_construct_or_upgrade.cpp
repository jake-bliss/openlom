#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/bldg_unit.h"
extern char g_556614[];
extern char player_table[];
struct Ui {
    void f4d05e0(int, lom_svpay) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
    void a() __asm__("__ZN4E3Gs27script_report_current_errorEv");
};
struct Map6q {
    int loc_index(int x, int y) __asm__("__ZN3Map9loc_indexEii");
    int insert_entity(void *e, int loc) __asm__("__ZN3Map13insert_entityEP6Entityi");
};
struct BX : BldgC {
    int building_construct_or_upgrade(int a0, int a1, int a2, int a3, int a4);
    char *f43e7b0() __asm__("__ZN4Self17building_get_cityEv");
};
extern Ui *game_script_vm;
extern int g_5aa184;
extern BX *g_579118;
extern Map6q g_5ae958;
extern void(__stdcall *g_54d0f8)(char *);
#include "../../include/lom/direct.h"
#include "../../include/lom/nfield.h"
#define S(a) ((char *)(a))
#define ID(x) PF(x, int, 0x28)
#define CLR(t) \
    do { \
        (t)->f44 = 0; \
        PF(t, int, 0x84) = -1; \
        PF(t, int, 0x88) = 0; \
    } while (0)
int BX::building_construct_or_upgrade(int a0, int a1, int a2, int a3, int a4)
{LOM_UNSHIFTED("src/eng/43eff0_building_construct_or_upgrade.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as V:__ZN2BX29building_construct_or_upgradeEiiiii:r:58896@src/eng/43eff0_building_construct_or_upgrade.cpp"); LOM_UNSHIFTED("src/eng/43eff0_building_construct_or_upgrade.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as V:__ZN2BX29building_construct_or_upgradeEiiiii:t~35:55812@src/eng/43eff0_building_construct_or_upgrade.cpp"); LOM_UNSHIFTED("src/eng/43eff0_building_construct_or_upgrade.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as V:__ZN2BX29building_construct_or_upgradeEiiiii:t~58:55812@src/eng/43eff0_building_construct_or_upgrade.cpp");
    int ret;
    char *p = 0;
#ifdef __clang__
    int tmp[2];
#define SITE(o, k) (((BldgUnit *)(o))->bldg_site_pos(tmp, k), tmp)
#else
    int tmp;
#define SITE(o, k) ((BldgUnit *)(o))->bldg_site_pos(&tmp, k)
#endif
    BX *t;
    int idx;
    int *pr;
    int k0, k1, loc;
    BldgC *nb;
    if (a0) {
        if (f58 == 0xd && a0 == 0xe) {
            int r = ((BldgUnit *)this)->bldg_findcity3_43de80_2(9);
            if (r == -1)
                { ret = 0; goto end; }
            g_state.find(r, 2);
        }
    }
    if (a2 > -1) {
        if (!((BldgUnit *)this)->bldg_tu_43e820_2(&p, a0, a1, a2))
            { ret = 0; goto end; }
    }
    if (a3 < 0)
        a3 = s56;
    if (f58 == 0xd && a0 == 0xe) {
        if (((BldgUnit *)this)->bldg_findcity3_43de80_2(9) == -1)
            { ret = 0; goto end; }
    }
    if (f58 == a0)
        idx = (lom_cld(8, &PF(this, int, 80)));
    else
        idx = ((BldgUnit *)this)->bldg_findcity3_43de80_2(a0);
    if (idx > -1) {
        t = (BX *)g_state.find(idx, 2);
        lom_cst(8, &(t->f5c),  (a1));
        if (a3 >= 0 && t->s56 != a3)
            t->s56 = (short)a3;
        if (a1 == 0)
            do { lom_cst(8, &((t)->f44),  (0)); lom_cst(8, &(PF(t, int, 264)),  (-1)); lom_cst(8, &(PF(t, int, 272)),  (0)); } while (0);
        t->vslot11();
        if (*(char *)&g_5aa180) {
            Ui *u = game_script_vm;
            int w = PF(t, int, 80);
            if (((GameScript *)u)->sp) {
                int n = --((GameScript *)u)->sp;
                int *st = ((int *)((GameScript *)u)->stack);
                lom_cst(8, &(st[(((lom_ix(n * 2) * 4 - 0) / 8 * 16 + 0) / 4)]),  (1));
                lom_cst(8, &(st[(((lom_ix(n * 2 + 1) * 4 - 4) / 8 * 16 + 8) / 4)]),  (w));
            } else {
                ((GameScript *)u)->error_code = 3;
                u->a();
                ((GameScript *)u)->error_code = 0;
                ((GameScript *)u)->error_aux = 0;
            }
            game_script_vm->f4d05e0(PF(&g_5aa180, int, 0), LOM_GPAY(g_5aa184));
        }
        goto done;
    }
    if (f58 == 0xd) {
        t = (BX *)g_state.find(((BldgUnit *)this)->building_find_child_of_type(a0), 2);
        if (t == 0) {
            if (a0 != 0xf) {
                t = (BX *)g_state.find(((BldgUnit *)this)->building_find_child_of_type(9), 2);
                if (t == 0) {
                    t = (BX *)g_state.find(((BldgUnit *)this)->building_find_child_of_type(0xa), 2);
                    if (t == 0)
                        t = (BX *)g_state.find(((BldgUnit *)this)->building_find_child_of_type(0xc), 2);
                }
            }
        }
        if (t) {
            if (t->f58 == 9 && a0 != 9) {
                BX *u = (BX *)g_state.find(((BldgUnit *)t)->building_find_child(), 2);
                if (u)
                    ((BldgUnit *)u)->building_destroy_with_annexes();
            }
            lom_cst(8, &(t->f5c),  (a1));
            if (a1 == 0)
                do { lom_cst(8, &((t)->f44),  (0)); lom_cst(8, &(PF(t, int, 264)),  (-1)); lom_cst(8, &(PF(t, int, 272)),  (0)); } while (0);
            lom_cst(8, &(t->f58),  (a0));
            t->s56 = (short)a3;
            t->vslot11();
            goto done;
        }
    }
    pr = SITE(this, a0);
    k0 = pr[0];
    k1 = (LOM_UNSHIFTED("src/eng/43eff0_building_construct_or_upgrade.cpp:134: []: object of unknown layout"), pr[1]);
    nb = new BldgC(f4c, s54, a3, a0, a1, PF(this, int, 80), PF(this, int, 80), PF(this, int, 80));
    loc = g_5ae958.loc_index(k0, k1);
    idx = g_5ae958.insert_entity(nb, loc);
    nb->vslot11();
    t = (BX *)g_state.find(idx, 2);
done:
    if (t == 0) {
        g_54d0f8(S(LOM_P2I(&g_556614)));
        { ret = 0; goto end; }
    }
    if (a0 == 9) {
        g_579118 = t;
        BX *r = (BX *)g_state.find(((BldgUnit *)t)->building_find_child(), 2);
        if (r == 0) {
            pr = SITE(t, 0xe);
            k0 = pr[0];
            k1 = (LOM_UNSHIFTED("src/eng/43eff0_building_construct_or_upgrade.cpp:151: []: object of unknown layout"), pr[1]);
            nb = new BldgC(f4c, s54, a3, 0xe, a1, PF(t, int, 80), PF(t, int, 80), PF(t, int, 80));
            loc = g_5ae958.loc_index(k0, k1);
            g_5ae958.insert_entity(nb, loc);
            nb->vslot11();
        } else {
            lom_cst(8, &(r->f58),  (0xe));
            lom_cst(8, &(r->f5c),  (lom_cld(8, &(f5c))));
            if (f5c == 0)
                do { lom_cst(8, &((r)->f44),  (0)); lom_cst(8, &(PF(r, int, 264)),  (-1)); lom_cst(8, &(PF(r, int, 272)),  (0)); } while (0);
            r->s56 = (short)a3;
            r->vslot11();
        }
    }
    if (a2 > -1) {
        char *P;
        if (a2 >= 0 && a2 < 16)
            P = (char *)&player_table + ((lom_ix(a2 * 7556) - 0) / 7556 * 8384 + 0);
        else
            P = 0;
        char *q = f43e7b0();
        if (q == 0)
            { ret = 0; goto end; }
        (*(int *)((char *)(void *)((lom_iptr)(q) | 0) + (328))) -= PF(p, int, 0xc) >> 8;
        PF(P, int, 3392) -= PF(p, int, 0x10);
        PF(P, unsigned, 5920) |= 0x40;
        PF(P, int, 3400) -= PF(p, int, 0x14);
        PF(P, unsigned, 5920) |= 0x40;
        PF(P, int, 3404) -= PF(p, int, 0x18);
        PF(P, unsigned, 5920) |= 0x40;
    }
    g_state.net_pop_unit2_4869d0(a2);
    ret = 1;
end:
    return ret;
}
