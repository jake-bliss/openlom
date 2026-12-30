#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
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
struct D5Ob : D5Vo {
    char p04[0x44 - 4];
    char lom_gap_0[64]; int f44;
    char lom_gap_1[4]; char p48[0x54 - 0x48];
    char lom_gap_2[12]; int f54;
};
#ifdef __LP64__
#include "../../include/lom/lp64.h"
struct LomOwnerRec52d710 {
    char p00[72];
    int f24;
    char p4c[LOM_PLSTRIDE - 76];
};
typedef char lom_owner_size[sizeof(LomOwnerRec52d710) == LOM_PLSTRIDE ? 1 : -1];
extern char player_table[];
#define D5Fn LomOwnerRec52d710
#else
struct D5Fn {
    char p00[0x24];
    int f24;
    char p28[0x1d84 - 0x28];
};
#endif
struct D5Ck {
    D5Ob *f482ac0(int id, int k) __asm__("__ZN9GameState4findEii");
    void *sel_find_current_army() __asm__("__ZN4G12Z21sel_find_current_armyEv");
    int owner_value_52d710(int id);
};
extern int g_5a9dd8;
extern int g_5a9dd4;
static inline D5Fn *d5_pl(int i)
{
    if (i < 0 || i > 15)
        return 0;
#ifdef __LP64__
    return (D5Fn *)player_table + i;
#else
    return (D5Fn *)((char *)&g_state + 0x5068) + i;
#endif
}
int D5Ck::owner_value_52d710(int id)
{
    D5Ob *e0;
    D5Ob *e2;
    D5Ob *e3;
    D5Ob *e1;
    D5Ob *e7;
    D5Fn *pl;
    int has;
    if (g_state.map.table.get(id) == 0)
        return -1;
    e0 = ((D5Ck *)&g_state)->f482ac0(id, 0);
    e2 = ((D5Ck *)&g_state)->f482ac0(id, 2);
    e3 = ((D5Ck *)&g_state)->f482ac0(id, 3);
    e1 = ((D5Ck *)&g_state)->f482ac0(id, 1);
    e7 = ((D5Ck *)&g_state)->f482ac0(id, 7);
    if (e7 != 0)
        e0 = ((D5Ck *)&g_state)->f482ac0(e7->f44, 0);
    has = sel_find_current_army() != 0;
    if (e0 != 0) {
        pl = d5_pl(e0->owner_idx());
        if (pl == 0)
            return g_5a9dd4;
        if (!has)
            return pl->f24;
        if (e0->owner_idx() == g_5a7d90[local_player_record_index].f0)
            return pl->f24;
    } else if (e2 != 0) {
        pl = d5_pl(e2->owner_idx());
        if (pl == 0)
            return g_5a9dd4;
        if (!has)
            return pl->f24;
        if (e2->owner_idx() == g_5a7d90[local_player_record_index].f0)
            return pl->f24;
    } else if (e3 != 0) {
        pl = d5_pl(e3->owner_idx());
        if (pl == 0)
            return g_5a9dd4;
        if (!has)
            return pl->f24;
        if (e3->owner_idx() == g_5a7d90[local_player_record_index].f0)
            return pl->f24;
    } else if (e1 != 0) {
        if (e1->f54 < 0)
            return -1;
        pl = d5_pl(e1->owner_idx());
        if (pl == 0)
            return g_5a9dd4;
        if (!has)
            return pl->f24;
        if (e1->owner_idx() == g_5a7d90[local_player_record_index].f0)
            return pl->f24;
    } else {
        return g_5a9dd8;
    }
    return g_5a9dd4;
}
