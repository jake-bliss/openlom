#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_tdalloc.h"
int TdAlloc::tileset_alloc(int ntiles, int nslots, int nrecs)
{
    int i, j;
    free_all();
    f14 = ntiles;
    f2c = nslots;
    f08 = nrecs;
    if (nrecs <= 0 || ntiles <= 0 || nslots <= 0)
        return 0;
    if ((f0c = (int *)eng_dbg_alloc(((long)(nrecs * 0x2c) / 44 * 48), eng_dbg_file, 0x3fa, 0)) == 0) {
        free_all();
        return 0;
    }
    for (i = 0; i < f08; i++)
        lom_cst(8, &(*(int *)((char *)f0c + ((lom_ix(i * 0x2c) - 0) / 44 * 48 + 0))),  (0));
    if ((f18 = (int *)eng_dbg_alloc(f2c * 4, eng_dbg_file, 0x3fa, 0)) == 0) {
        free_all();
        return 0;
    }
    if ((f24 = (char *)eng_dbg_alloc(f2c * 32, eng_dbg_file, 0x3fa, 0)) == 0) {
        free_all();
        return 0;
    }
    f30 = 0;
    if ((f34 = (int *)eng_dbg_alloc(f2c * 4, eng_dbg_file, 0x3fa, 0)) == 0) {
        free_all();
        return 0;
    }
    if ((f38 = (int *)eng_dbg_alloc(f2c * 4, eng_dbg_file, 0x3fa, 0)) == 0) {
        free_all();
        return 0;
    }
    if ((f1c = (int *)eng_dbg_alloc(f14 * 4, eng_dbg_file, 0x3fa, 0)) == 0) {
        free_all();
        return 0;
    }
    if ((f20 = (int *)eng_dbg_alloc(f14 * 4, eng_dbg_file, 0x3fa, 0)) == 0) {
        free_all();
        return 0;
    }
    if ((f10 = (char *)eng_dbg_alloc(f14 * 0x58, eng_dbg_file, 0x3fa, 0)) == 0) {
        free_all();
        return 0;
    }
    f154 = new Elem10[f2c];
    if (f154 == 0) {
        free_all();
        return 0;
    }
    f5095a0();
    for (i = 0; i < f2c; i++)
        f18[i] = -1;
    for (i = 0; i < f14; i++) {
        char *p = f10 + i * 0x58;
        *(int *)p = 0;
        p[4] = 0;
        for (j = 0; j < 8; j++)
            *(int *)(f10 + i * 0x58 + 0x38 + j * 4) = 0;
    }
    f00 = 0;
    return 1;
}
