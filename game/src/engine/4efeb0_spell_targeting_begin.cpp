#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap12.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/uslot.h"
#ifdef __LP64__
#define LOM_SLOTID(a, j) (*(int *)((char *)(a) + LOM_USLOTF(j, 0xe4)))
#else
#define LOM_SLOTID(a, j) ((a)[((j) + 3) * 0x13])
#endif
struct __attribute__((aligned(8))) Obj4efeb0 {
    char p00[0x28];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char p2c[0x4c - 0x2c];
    int w[1];
};
struct RQ4efeb0 {
    Obj4efeb0 *sel_find_current_army() __asm__("__ZN4G12Z21sel_find_current_armyEv");
    int f52c8a0() __asm__("__ZN5G12Z77f52c8a0Ev");
};
extern int g_584c58;
extern int g_584c64;
extern int g_584c68;
extern int g_584c6c;
extern int g_584c78;
extern int g_584c7c;
extern int g_584c80;
extern int g_584c8c;
extern int g_584c90;
struct __attribute__((aligned(8))) C4efeb0 {
    char p00[0xc];
    char lom_gap_0[12]; int kind;
    char lom_gap_1[4]; char p10[0x48 - 0x10];
    char lom_gap_2[28]; int f48;
    int spell_targeting_begin();
};
int C4efeb0::spell_targeting_begin()
{
    Obj4efeb0 *o = ((RQ4efeb0 *)&g_5a7d90[local_player_record_index])->sel_find_current_army();
    if (o == 0)
        return 0;
    int idx = ((RQ4efeb0 *)&g_5a7d90[local_player_record_index])->f52c8a0();
    if (idx < 0)
        return 0;
    g_584c58 = f48;
    g_584c78 = g_5a7d90[local_player_record_index].f0;
    int w = o->f28;
    g_584c80 = idx;
    g_584c7c = w;
#ifdef __LP64__
    g_584c8c = ( lom_cld ( 8 , & LOM_SLOTID(o, idx)) ) ;
#else
    g_584c8c = PF(o, int, (idx + 3) * 0x4c);
#endif
    g_584c90 = -1;
    switch (kind) {
    case 3:
        g_res.ui_state(1);
        g_584c64 = g_584c7c;
        g_584c68 = g_584c7c;
        g_584c6c = g_584c80;
        g_res.cls4_tu_4f07c0(&g_584c58);
        g_res.ui_state(0);
        return 1;
    case 0:
        g_res.ui_state(2);
        return 1;
    case 1:
    case 2:
        g_res.ui_state(3);
        return 1;
    case 4:
        g_res.ui_state(4);
        return 1;
    }
    return 0;
}
