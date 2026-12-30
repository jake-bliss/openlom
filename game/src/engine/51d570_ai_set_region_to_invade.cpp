#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11E {
    char pad[0xb8];
    char lom_gap_0[68]; int v;
    void ai_set_region_to_invade(int x);
};
void G11E::ai_set_region_to_invade(int x)
{
    v = x;
}
