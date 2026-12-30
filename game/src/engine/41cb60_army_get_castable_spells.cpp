#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g8bs.h"
#ifdef __LP64__
struct LomSlotDef41cb60 { void *vt; long long f4, f8; int fc; };
#endif
extern char player_table[];
struct Tb {
    char *f4efe80(int) __asm__("__ZN1T12cls4_get_recEi");
};
struct SQ {
    lom_iptr f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    int f525fc0() __asm__("__ZN5G12Sl7f525fc0Ev");
    int f4287c0(int) __asm__("__ZN5G1DS419art_has_type_4287c0Ei");
};
extern int spell_table;
extern Rec1k g_rec_5a8078[];
static __inline void PUSH(char *vm, int x, int y)
{
    int xx = x, yy = y;
    if (((GameScript *)vm)->sp) {
        int n_ = --((GameScript *)vm)->sp;
        int *st_ = ((int *)((GameScript *)vm)->stack);
        lom_cst(8, &(st_[(((lom_ix(n_ * 2) * 4 - 0) / 8 * 16 + 0) / 4)]),  (xx));
        lom_cst(8, &(st_[(((lom_ix(n_ * 2 + 1) * 4 - 4) / 8 * 16 + 8) / 4)]),  (yy));
    } else {
        ((GameScript *)vm)->error_code = 3;
        ((GameScript *)vm)->report();
        ((GameScript *)vm)->error_code = 0;
        ((GameScript *)vm)->error_aux = 0;
    }
}
struct ArmyK : ArmyA {
    void army_get_castable_spells(char *vm, unsigned mask);
};
void ArmyK::army_get_castable_spells(char *vm, unsigned mask)
{
    int cnt = 0;
    int found = 0;
    int sel;
    int n = unit_count;
    if (n == 1) {
        cnt = n;
        sel = 0;
    } else {
        int i;
        for (i = 0; i < n; i++)
            if ((1 << i) & mask) {
                cnt++;
                sel = i;
            }
    }
    if (cnt == 1) {
        int own = this->owner;
        char *P = (own >= 0 && own < 16) ? (char *)&player_table + ((lom_ix(own * 7556) - 0) / 7556 * 8384 + 0) : 0;
        if (P == 0) {
            PUSH(vm, 1, 0);
            return;
        }
        int i = 0;
        if (spell_table > 0) {
            do {
                char *e = ((Tb *)&spell_table)->f4efe80(i);
                if (e && ((G8Bs *)(P + ( 104 )))->f4beef0(PF(e, int, 116)) == 1) {
                    SQ *s = (SQ *)&slots[sel];
                    int flag = 0;
                    int st = g_rec_5a8078[local_player_record_index].state;
                    if (s) {
                        if (st == 3) {
                            if (PF(e, char, 0) & 1)
                                flag = 1;
                        } else if (s && st == 2) {
                            if (PF(e, char, 0) & 2)
                                flag = 1;
                        }
                    }
                    lom_iptr eb = s->f521e00();
                    if (flag) {
                        flag = 0;
#ifdef __LP64__
                        if (s->f525fc0() == 0 && ((LomSlotDef41cb60 *)PF(s, char *, 32))->fc >= PF(e, int, 100)) {
#else
                        if (s->f525fc0() == 0 && PF(PF(s, char *, 0x14), int, 0xc) >= PF(e, int, 0x38)) {
#endif
                            if (eb && PF((char *)eb, int, 56) == PF(e, int, 16))
                                flag = 1;
                            else if (s->f4287c0(i))
                                flag = 1;
                        }
                        if (flag) {
                            PUSH(vm, 1, i);
                            PUSH(vm, 1, PF(e, int, 104));
                            found++;
                        }
                    }
                }
                i++;
            } while (i < spell_table);
        }
    }
    PUSH(vm, 1, found);
}
