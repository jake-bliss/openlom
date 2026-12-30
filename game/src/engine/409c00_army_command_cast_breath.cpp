#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
struct __attribute__((aligned(8))) G1BEnt {
    char p00[0x28];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char p2c[4];
    char lom_gap_2[4]; unsigned f30;
    char lom_gap_3[4]; char p34[0x14];
    char lom_gap_4[20]; int f48;
    char lom_gap_5[4]; char p4c[0x74];
    char lom_gap_6[108]; unsigned char command;
    unsigned char fc1;
    short command_arg;
};
int __stdcall army_command_cast_breath(G1BEnt *a, G1BEnt *b)
{
    if ((~a->f30 & 0x100) != 0 && (~b->f30 & 0x100) != 0 && a->f48 != b->f48) {
        int t = b->f28;
        a->command = 0x18;
        a->fc1 = 0;
        a->command_arg = (short)t;
        return 1;
    }
    return 0;
}
