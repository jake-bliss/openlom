#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G3CImpRec {
    char p[0xc];
    char lom_gap_0[4]; int v;
};
struct G3CImpReg {
    G3CImpRec *graphic_get_doodad(int) __asm__("__ZN8G6ImpArr18graphic_get_doodadEi");
};
extern G3CImpReg imp_table;
struct __attribute__((aligned(8))) G3CImpKey {
    int id;
    int imp_lookup_c();
};
int G3CImpKey::imp_lookup_c()
{
    G3CImpRec *r = imp_table.graphic_get_doodad(id);
    if (r == 0)
        return 0;
    return r->v;
}
