#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
struct __attribute__((aligned(8))) P4f2470 { int f00; char lom_gap_0[4]; int  f04; char lom_gap_1[4]; int  f08; char lom_gap_2[4]; int  f0c; char lom_gap_3[4]; int  f10; char lom_gap_4[4]; int  f14; char lom_gap_5[4]; int  f18; char lom_gap_6[4]; int  f1c; char lom_gap_7[4]; int  f20; char lom_gap_8[4]; int  f24; char lom_gap_9[4]; int  f28; char lom_gap_10[4]; int  f2c; char lom_gap_11[4]; int  f30; char lom_gap_12[4]; int  f34; char lom_gap_13[4]; int  f38; };
#endif
extern int g_584a38[];
void spell_cast_data_field_table_init(void)
{
    g_584a38[2] = LOM_VOFF(P4f2470, 0x4);
    g_584a38[0] = LOM_VOFF(P4f2470, 0x0);
    g_584a38[1] = 0;
    g_584a38[3] = 0;
    g_584a38[4] = LOM_VOFF(P4f2470, 0xc);
    g_584a38[5] = 0;
    g_584a38[6] = LOM_VOFF(P4f2470, 0x8);
    g_584a38[7] = 0;
    g_584a38[8] = LOM_VOFF(P4f2470, 0x14);
    g_584a38[9] = 0;
    g_584a38[10] = LOM_VOFF(P4f2470, 0x10);
    g_584a38[11] = 0;
    g_584a38[12] = LOM_VOFF(P4f2470, 0x24);
    g_584a38[13] = 0;
    g_584a38[14] = LOM_VOFF(P4f2470, 0x28);
    g_584a38[15] = 0;
    g_584a38[16] = LOM_VOFF(P4f2470, 0x34);
    g_584a38[17] = 0;
    g_584a38[18] = LOM_VOFF(P4f2470, 0x38);
    g_584a38[19] = 0;
    g_584a38[20] = 0;
    g_584a38[21] = -1;
}
