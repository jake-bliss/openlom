#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
struct __attribute__((aligned(8))) G1BSlot {
    char p00[0x4c];
    unsigned unit_can_spit_web() __asm__("__ZN5G12Sl17unit_can_spit_webEv");
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) G1BT {
    char p00[0x4c];
    char lom_gap_0[76]; int f4c;
    char lom_gap_1[4]; char p50[0x74];
    char lom_gap_2[108]; G1BSlot slot[1];
    unsigned army_slot_can_spit_web(int i);
};
unsigned G1BT::army_slot_can_spit_web(int i)
{
    if (i >= 0 && i < f4c)
        return slot[i].unit_can_spit_web();
    return 0;
}
