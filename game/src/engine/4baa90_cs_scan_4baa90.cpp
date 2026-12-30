#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/surfaces.h"
#include "../../include/lom/types/army_unit.h"
struct __attribute__((aligned(8))) D4Own {
    char p[0x68];
    char lom_gap_0[60]; int f68;
};
struct D4Ls {
    ArmyUnit *f4fbe60(ArmyUnit *prev, int k) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei");
};
extern D4Ls map_entity_table;
struct D4Pl {
    void f4bbb70(int *a, int *b) __asm__("__ZN10E2Tn4bbb7023player_find_leader_slotEPiS0_");
};
struct D4Cs {
    char p[0x18];
    int f18;
    D4Own *f1c;
    int f20, f24, f28, f2c;
    int *f30;
    int f34, f38;
    void cs_scan_4baa90();
};
void D4Cs::cs_scan_4baa90()
{
    f20 = -1;
    f24 = -1;
    f2c = -1;
    f28 = 0;
    int idx = f1c->f68;
    D4Pl *pl;
    if (idx < 0 || idx >= 16)
        pl = 0;
    else
        pl = (D4Pl *)&g_state.players[idx];
    if (pl != 0) {
        int a;
        int c[3];
        pl->f4bbb70(&a, c);
        if (g_state.lookup_army(a, 0x2f) != 0) {
            f2c = a;
            int cnt = 0;
            for (ArmyUnit *ar = map_entity_table.f4fbe60(0, 0); ar != 0; ar = map_entity_table.f4fbe60(ar, 0)) {
                if (ar->chk_51c170() != 0)
                    cnt++;
            }
            f34 = 0;
            if (f38 < cnt) {
                if (f30 != 0)
                    eng_dbg_free(f30, eng_dbg_file, 0x3f6, 0);
                f30 = (int *)eng_dbg_alloc(cnt << 4, eng_dbg_file, 0x3fa, 0);
                f38 = f30 != 0 ? cnt : 0;
            }
            if (f38 != 0 && cnt != 0) {
                for (ArmyUnit *ar = map_entity_table.f4fbe60(0, 0); ar != 0; ar = map_entity_table.f4fbe60(ar, 0)) {
                    int i = 0;
                    if (ar->chk_51c170() != 0) {
                        int sum = 0;
                        f30[f34 * 4] = lom_cld(8, &(ar->id));
                        f30[f34 * 4 + 1] = lom_cld(8, &(ar->location));
                        f30[f34 * 4 + 2] = 0x7ffffffe;
                        if (ar->unit_count > 0) {
                            int *pv = &ar->slots[0].w[4];
                            do {
                                int own = ar->id;
                                int v;
                                if ((pv[(12)] & 8) != 0) {
                                    pv[(12)] &= ~8;
                                    Slot4c *r = &ar->slots[i];
                                    char *t = r->f521e00();
                                    if (t == 0) {
                                        *pv = 1;
                                        v = 1;
                                    } else {
                                        unsigned tg = *(unsigned *)(t + (344));
                                        c[2] = lom_cld(8, &(*(int *)(t + (352))));
                                        if ((char)tg == 6 && (tg & 0x100) == 0) {
                                            v = (int)r->f522080(t, own, i);
                                        } else {
                                            *pv = 1;
                                            v = 1;
                                        }
                                    }
                                } else {
                                    v = *pv;
                                }
                                pv += (30);
                                sum += v;
                                i++;
                            } while (i < ar->unit_count);
                        }
                        f30[f34 * 4 + 3] = sum;
                        f34++;
                    }
                }
                f18 = 1;
                return;
            }
        }
    }
    f18 = 5;
}
