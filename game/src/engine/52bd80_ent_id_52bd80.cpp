#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
struct __attribute__((aligned(8))) D2Et {
    int vt;
    char lom_gap_0[4]; int kind;
    char lom_gap_1[4]; char p08[0x1c - 8];
    char lom_gap_2[20]; int f1c;
    char lom_gap_3[4]; char p20[0x44 - 0x20];
    char lom_gap_4[36]; int f44;
    char lom_gap_5[4]; char p48[0x54 - 0x48];
    char lom_gap_6[12]; int f54;
};
int __stdcall ent_id(int a, int b)
{
    D2Et *e = (D2Et *)map_entity_table.f4f6000(((Map *)&g_5ae958)->find_id(a, b));
    if (e != 0) {
        switch (e->kind) {
        case 1:
            if (e->f54 < 0)
                e = 0;
            break;
        case 7: {
            lom_uptr u = ((G12Cb *)&g_5aa12c)->f482ac0(e->f44, 0);
            if (u != 0)
                return ((D2Et *)u)->f1c;
            break;
        }
        }
    }
    return e != 0 ? e->f1c : ((Map *)&g_5ae958)->map_loc_at_screen(a, b);
}
