#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G3CImpRec10 {
    char p[0x10];
    char lom_gap_0[4]; int v;
};
struct G3CImpReg10 {
    G3CImpRec10 *graphic_get_doodad(int) __asm__("__ZN8G6ImpArr18graphic_get_doodadEi");
};
extern G3CImpReg10 imp_table;
struct __attribute__((aligned(8))) G3CImpKey10 {
    int id;
    int imp_lookup_10();
};
int G3CImpKey10::imp_lookup_10()
{
    G3CImpRec10 *r = imp_table.graphic_get_doodad(id);
    if (r == 0)
        return 0;
    return r->v;
}
