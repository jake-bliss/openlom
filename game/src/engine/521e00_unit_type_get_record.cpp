#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11Ent {
    int w[250];
char lom_gap_0[104]; };
extern int g_5cd2f0;
extern G11Ent *g_5cd2f4;
struct __attribute__((aligned(8))) G11Id {
    int idx;
    G11Ent *unit_type_get_record();
};
G11Ent *G11Id::unit_type_get_record()
{
    if (idx >= 0 && idx < g_5cd2f0 && g_5cd2f4)
        return &g_5cd2f4[idx];
    return 0;
}
