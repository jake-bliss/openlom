#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
struct __attribute__((aligned(8))) G1BRec {
    char p00[0x1c];
    char lom_gap_0[28]; int f1c;
    char lom_gap_1[4]; char p20[0x144];
    char lom_gap_2[68]; int f164;
};
struct G1BSlot {
    G1BRec *f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
};
struct __attribute__((aligned(8))) G1BT {
    char p00[0xc4];
    char lom_gap_0[188]; G1BSlot s;
    int city_slot_is_type22_40a970();
};
int G1BT::city_slot_is_type22_40a970()
{
    G1BRec *r = s.f521e00();
    if (r->f164 == 0x16 && r->f1c == 0)
        return 1;
    return 0;
}
