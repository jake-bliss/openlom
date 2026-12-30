#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
extern char g_555c68[], g_555c9c[], g_555cd0[], player_table[];
struct __attribute__((aligned(8))) Val {
    int t;
    char lom_gap_0[4]; int v;
};
struct __attribute__((aligned(8))) Rc {
    char p[0x14];
    char lom_gap_0[4]; int t;
    char lom_gap_1[4]; int v;
};
struct Ui {
    void script_raise_error_message(char *) __asm__("__ZN4G9Sx26script_raise_error_messageEPc");
    void f4d09a0(int, lom_svpay, int) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
    void f404ab0(int) __asm__("__ZN10GameScript11raise_errorEi");
    void a() __asm__("__ZN4E3Gs27script_report_current_errorEv");
};
struct Ex : Entity {
    Rc *army_find_champion_with_brain(Val *) __asm__("__ZN8G1CArmyC29army_find_champion_with_brainEPi");
};
struct Tq {
    Ex *f4a8330(int, int) __asm__("__ZN3Map17loc_find_of_classEii");
    Ex *f4a8360(int) __asm__("__ZN3Map14loc_first_armyEi");
};
struct Pl {
    int f4bb5a0() __asm__("__ZN4G8Tn7f4bb5a0Ev");
};
struct Gq {
    void f47c570(void *, int) __asm__("__lom_abi_65d8558cfc");
};
struct ArmyW : ArmyA {
    int army_order_long_move(int, int, int, int, int, int);
};
extern int current_player;
extern void *g_5ae950;
extern Tq g_5ae958;
extern Ui *game_script_vm;
extern int g_5787d0;
extern int g_5787d4;
extern int champion_brain_army_id;
int __cdecl f4026a0(Val *, int *, int *, int *) __asm__("__Z19script_value_decodePK11ScriptValuePiS2_Pf");
#define S(a) ((char *)(a))
#define PUSH(u, x, y) \
    do { \
        if (PF(u, int, 0x54)) { \
            int n_ = --PF(u, int, 0x54); \
            int *st_ = PF(u, int *, 0x50); \
            st_[n_ * 2] = (x); \
            st_[n_ * 2 + 1] = (y); \
        } else { \
            PF(u, int, 0x90) = 3; \
            ((Ui *)(u))->a(); \
            PF(u, int, 0x90) = 0; \
            PF(u, int, 0xa4) = 0; \
        } \
    } while (0)
#define BAD(u, c) \
    do { \
        PF(u, int, 0x90) = (c); \
        ((Ui *)(u))->a(); \
        PF(u, int, 0x90) = 0; \
        PF(u, int, 0xa4) = 0; \
    } while (0)
int ArmyW::army_order_long_move(int a0, int a1, int a2, int a3, int a4, int a5)
{
    struct Loc { Val val; char *P; int ok; int l24, l28, l2c, l30, l34, l38, l3c; int found; } L;
    Val &val = L.val;
    char *&P = L.P;
    int &ok = L.ok;
    int &l24 = L.l24;
    int &l2c = L.l2c;
    int &l30 = L.l30;
    int &l28 = L.l28;
    int &l34 = L.l34;
    int &l38 = L.l38;
    int &found = L.found;
    found = 0;
    if (owner != current_player && ((ArmyUnit *)this)->f420560())
        return 0;
    int own = owner;
    P = (own >= 0 && own < 16) ? (char *)player_table + ((lom_ix(own * 7556) - 0) / 7556 * 8384 + 0) : 0;
    if (P == 0)
        return 0;
    if ((PF(P, char, 5920) & 2) && g_5ae950 != this) {
        Ex *x = g_5ae958.f4a8330(a0, 1);
        if (x && (PF(x, char, 96) & 0x80) && ((Entity *)x)->tsprite_all_ready() == 0)
            game_script_vm->script_raise_error_message(S(g_555cd0));
        Ex *y = g_5ae958.f4a8360(a0);
        if (y) {
            Rc *c = y->army_find_champion_with_brain((Val *)&L.l3c);
            if (c) {
                Ui *u = game_script_vm;
                int w = y->id;
                ok = 0;
                do { if (((GameScript *)u)->sp) { int n_ = --((GameScript *)u)->sp; int *st_ = ((int *)((GameScript *)u)->stack); lom_cst(8, &(st_[(((lom_ix(n_ * 2) * 4 - 0) / 8 * 16 + 0) / 4)]),  ((1))); lom_cst(8, &(st_[(((lom_ix(n_ * 2 + 1) * 4 - 4) / 8 * 16 + 8) / 4)]),  ((w))); } else { ((GameScript *)u)->error_code = 3; ((Ui *)(u))->a(); ((GameScript *)u)->error_code = 0; ((GameScript *)u)->error_aux = 0; } } while (0);
                game_script_vm->f4d09a0(g_5787d0, LOM_GPAY(g_5787d4), 0);
                u = game_script_vm;
                if (((GameScript *)u)->sp < ((GameScript *)u)->stack_limit) {
                    int n = ++((GameScript *)u)->sp;
                    int *st = ((int *)((GameScript *)u)->stack);
                    lom_cst(8, &(val.t),  (lom_cld(8, &(st[(((lom_ix(n * 2 - 2) * 4 - -8) / 8 * 16 + -16) / 4)]))));
                    val.v = lom_cld(8, &(st[(((lom_ix(n * 2 - 1) * 4 - -4) / 8 * 16 + -8) / 4)]));
                } else {
                    ((Ui *)u)->f404ab0(6);
                    lom_cst(8, &(val.t),  (0));
                    val.v = val.v;
                }
                if (!f4026a0(&val, &ok, &l24, &l28))
                    do { ((GameScript *)u)->error_code = (0xe); ((Ui *)(u))->a(); ((GameScript *)u)->error_code = 0; ((GameScript *)u)->error_aux = 0; } while (0);
                if (ok) {
                    Rc *z = ((Ex *)this)->army_find_champion_with_brain(&val);
                    if (z) {
                        Rc *r1 = c;
                        Rc *r2 = z;
                        int res;
                        if (r1->t == r2->t && r1->v == r2->v) {
                            res = 1;
                        } else if ((char)r1->t == 5 && (char)r2->t == 5) {
                            res = r1->v == r2->v;
                        } else if (f4026a0((Val *)&r1->t, &l30, &l2c, &l24) && f4026a0((Val *)&r2->t, &l38, &l34, &l28)) {
                            int s = r1->t & 0xff;
                            if (s == 4) {
                                res = *(float *)&l24 == *(float *)&l28;
                            } else {
                                int t2 = r2->t & 0xff;
                                if (t2 == 4)
                                    res = *(float *)&l24 == *(float *)&l28;
                                else if (s == 2 || t2 == 2)
                                    res = l2c == l34;
                                else
                                    res = l30 == l38;
                            }
                        } else {
                            res = 0;
                        }
                        if (res)
                            found = 1;
                    }
                    if (!found)
                        game_script_vm->script_raise_error_message(S(g_555c9c));
                    found = 0;
                }
            }
        }
        if (((Ex *)this)->army_find_champion_with_brain(&val) && champion_brain_army_id != id) {
            Ui *u = game_script_vm;
            int d = 0;
            do { if (((GameScript *)u)->sp) { int n_ = --((GameScript *)u)->sp; int *st_ = ((int *)((GameScript *)u)->stack); lom_cst(8, &(st_[(((lom_ix(n_ * 2) * 4 - 0) / 8 * 16 + 0) / 4)]),  ((1))); lom_cst(8, &(st_[(((lom_ix(n_ * 2 + 1) * 4 - 4) / 8 * 16 + 8) / 4)]),  ((lom_cld(8, &(id))))); } else { ((GameScript *)u)->error_code = 3; ((Ui *)(u))->a(); ((GameScript *)u)->error_code = 0; ((GameScript *)u)->error_aux = 0; } } while (0);
            game_script_vm->f4d09a0(g_5787d0, LOM_GPAY(g_5787d4), 0);
            u = game_script_vm;
            if (((GameScript *)u)->sp < ((GameScript *)u)->stack_limit) {
                int n = ++((GameScript *)u)->sp;
                int *st = ((int *)((GameScript *)u)->stack);
                lom_cst(8, &(val.t),  (lom_cld(8, &(st[(((lom_ix(n * 2 - 2) * 4 - -8) / 8 * 16 + -16) / 4)]))));
                val.v = lom_cld(8, &(st[(((lom_ix(n * 2 - 1) * 4 - -4) / 8 * 16 + -8) / 4)]));
            } else {
                ((GameScript *)u)->error_code = 6;
                ((Ui *)u)->a();
                ((GameScript *)u)->error_code = 0;
                ((GameScript *)u)->error_aux = 0;
                lom_cst(8, &(val.t),  (0));
            }
            switch (val.t & 0xff) {
            case 1:
                d = val.v;
                break;
            case 2:
                d = val.v >> 8;
                break;
            case 4:
                d = (int)*(float *)&val.v;
                break;
            default:
                do { ((GameScript *)u)->error_code = (0xe); ((Ui *)(u))->a(); ((GameScript *)u)->error_code = 0; ((GameScript *)u)->error_aux = 0; } while (0);
            }
            if (d)
                game_script_vm->script_raise_error_message(S(g_555c68));
        }
    }
    if (location == a0)
        return 0;
    flags |= 2;
    if (((Pl *)P)->f4bb5a0()) {
        int sbuf[58];
        sbuf[0] = lom_cld(8, &(id));
        sbuf[1] = a3;
        sbuf[2] = a2;
        sbuf[4] = lom_cld(8, &(location));
        sbuf[5] = a0;
        sbuf[6] = a1;
        sbuf[7] = a4;
        sbuf[8] = 0;
        ((Gq *)&g_state)->f47c570(sbuf, a5);
    }
    return 1;
}
