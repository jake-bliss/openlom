#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11D {
    char pad[0xb8];
    char lom_gap_0[68]; int v;
    int ai_get_region_to_invade();
};
int G11D::ai_get_region_to_invade()
{
    return v;
}
