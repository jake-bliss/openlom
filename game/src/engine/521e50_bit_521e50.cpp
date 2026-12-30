#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11Ent {
    int w[250];
char lom_gap_0[104]; };
struct G11Id {
    int idx;
    G11Ent *f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    int bit_521e50();
};
int G11Id::bit_521e50()
{
    G11Ent *e = f521e00();
    if (!e)
        return 0;
    return ((unsigned)e->w[(10)] >> 18) & 1;
}
