#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct G3PU {
    char b[0x5dc - 4];
    G3PU(int) __asm__("__ZN5ArmyCC1Ei");
    void f4163a0(void *) __asm__("__ZN5ArmyH16army_append_slotEP6Slot4c");
    void f41efa0(int) __asm__("__ZN5Ent4114army_set_stateEi");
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
    virtual void go();
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
char lom_gap_0[912]; };
struct G3PTmp {
    int a; char lom_gap_0[4]; int  b; char lom_gap_1[4]; int  c; int  d; int  e;
    lom_iptr f; lom_iptr  g; lom_iptr  h;
    char rest[0x4c - 0x20];
    G3PTmp() __asm__("__lom_thisret___ZN5G12St7f526e40Ev");
    ~G3PTmp() __asm__("__lom_thisret___ZN5G12St7f526e90Ev");
char lom_gap_2[20]; };
struct G3PSub {
    int f455660(int) __asm__("__ZN9G3ASlots310slots3_getEi");
    void f455890(int, int, int, int, int) __asm__("__ZN9G3AArmy5s9army_set5Eiicii");
    void f455290(int, int) __asm__("__ZN5G2rSl21spell_set_idx3_455290Eii");
};
extern G3PSub g_5ae8e8;
extern int g_5ae920;
extern int combat_defender_player;
extern int g_5cd2f0;
extern char *g_5cd2f4;
extern unsigned char g_5ae935;
struct G3PGrid : Map {
    void city_battle_place_gate(int x, int y, int d);
};
void G3PGrid::city_battle_place_gate(int x, int y, int d)
{
    if (x >= 0 && x < this->lw && y >= 0 && y < this->lh && g_5ae920 >= 0) {
        G3PU *u = new G3PU(combat_defender_player);
        if (u) {
            G3PTmp t;
            int idx = g_5ae8e8.f455660(0);
            char *p;
            if (idx < 0 || idx >= g_5cd2f0 || g_5cd2f4 == 0) p = 0;
            else p = g_5cd2f4 + ((lom_ix(idx * 1000) - 0) / 1000 * 1104 + 0);
            if (p) {
#ifdef __LP64__
                *(lom_iptr *)&t.a = idx;
#else
                t.a = idx;
#endif
                int ge = g_5ae920;
#ifdef __LP64__
                *(lom_iptr *)&t.b = ge;
#else
                t.b = ge;
#endif
                t.d = 0;
                t.e = 0;
                u->f4163a0(&t);
                t.g = 0;
                t.h = 0;
                t.f = 0;
                lom_cst(8, &(PF(u, int, 136)),  (d));
                int k = loc_index(x, y);
                lom_cst(8, &(PF(u, int, 56)),  (k));
                insert_entity_2(u, k);
                g_5ae8e8.f455890(x, y, d, PF(u, int, 80), PF(u, int, 144));
                g_5ae8e8.f455290(0, PF(u, int, 80));
                u->f41efa0(0xf);
                g_5ae935 = 7;
                u->go();
                touch_cells_456e70(x, y, d);
                cell_mask_edit_456670(x, y, d, 0);
            }
        }
    }
}
