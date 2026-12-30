#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#ifdef __LP64__
static __attribute__((noinline)) unsigned char lom_rb(const void *b, unsigned long i) { return *(const unsigned char *)((unsigned long)b + i); }
int __cdecl lbm_read_size(unsigned *param_1, int param_2, int *param_3, int *param_4)
{
    const void *b = param_1;
    unsigned char lo[4];
    *param_3 = 0;
    *param_4 = 0;
    for (int k = 0; k < 4; k++)
        lo[k] = lom_rb(b, k);
    unsigned long q = 4;
    int n = 0;
    if (0 < param_2) {
        do {
            if (g7_548ed0(lo, bmhd_chunk_tag, 4) == 0)
                break;
            lo[0] = lo[1];
            lo[1] = lo[2];
            lo[2] = lo[3];
            lo[3] = lom_rb(b, q);
            q++;
            n++;
        } while (n < param_2);
    }
    if (g7_548ed0(lo, bmhd_chunk_tag, 4) == 0) {
        *param_3 = lom_rb(b, (LOM_UNSHIFTED("src/eng/4a2810_lbm_read_size.cpp:27: +: object of unknown layout"), q + 4)) * 0x100 + lom_rb(b, (LOM_UNSHIFTED("src/eng/4a2810_lbm_read_size.cpp:27: +: object of unknown layout"), q + 5));
        *param_4 = lom_rb(b, (LOM_UNSHIFTED("src/eng/4a2810_lbm_read_size.cpp:28: +: object of unknown layout"), q + 6)) * 0x100 + lom_rb(b, (LOM_UNSHIFTED("src/eng/4a2810_lbm_read_size.cpp:28: +: object of unknown layout"), q + 7));
        return 1;
    }
    return 0;
}
#else
int __cdecl lbm_read_size(unsigned *param_1, int param_2, int *param_3, int *param_4)
{
    unsigned char uVar1;
    int *piVar3;
    int iVar4;
    int iVar5;
    unsigned char *puVar6;
    int iVar7;
    unsigned lo;
    struct { unsigned char b[8]; unsigned pad; } t;
    piVar3 = param_3;
    iVar5 = param_2;
    *param_3 = 0;
    *param_4 = 0;
    lo = *param_1;
    puVar6 = (unsigned char *)(param_1 + 1);
    iVar7 = 0;
    if (0 < param_2) {
        do {
            iVar4 = g7_548ed0((unsigned char *)&lo, bmhd_chunk_tag, 4);
            if (iVar4 == 0)
                break;
            iVar4 = 1;
            do {
                *((unsigned char *)&lo + iVar4 - 1) = *((unsigned char *)&lo + iVar4);
                iVar4 = iVar4 + 1;
            } while (iVar4 < 4);
            uVar1 = *puVar6;
            puVar6 = puVar6 + 1;
            iVar7 = iVar7 + 1;
            *((unsigned char *)&lo + 3) = uVar1;
        } while (iVar7 < iVar5);
    }
    iVar5 = g7_548ed0((unsigned char *)&lo, bmhd_chunk_tag, 4);
    if (iVar5 == 0) {
        ((unsigned *)t.b)[0] = ((unsigned *)puVar6)[0];
        ((unsigned *)t.b)[1] = ((unsigned *)puVar6)[1];
        *piVar3 = t.b[4] * 0x100 + t.b[5];
        *param_4 = t.b[6] * 0x100 + t.b[7];
        return 1;
    }
    return 0;
}
#endif
