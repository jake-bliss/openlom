#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11C {
    char pad[0x6c];
    char lom_gap_0[60]; int n;
    void ai_advance_phase();
};
void G11C::ai_advance_phase()
{
    n++;
}
