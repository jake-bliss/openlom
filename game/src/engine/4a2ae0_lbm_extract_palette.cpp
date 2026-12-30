#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
static __attribute__((noinline)) unsigned char lom_rb(const void *b, unsigned long i) { return *(const unsigned char *)((unsigned long)b + i); }
static __attribute__((noinline)) const unsigned char *lom_rp(const void *b, unsigned long i) { return (const unsigned char *)((unsigned long)b + i); }
#define RB(b, i) lom_rb(b, i)
#define RP(b, i) lom_rp(b, i)
int __cdecl lbm_extract_palette(const unsigned char *data, int size, unsigned char *pal)
{
    int pos = 0;
    int lim = size - 3;
    if (lim != 0) {
        do {
            if (RB(data, pos) == 0x43 && RB(data, pos + 1) == 0x4d && RB(data, pos + 2) == 0x41 && RB(data, pos + 3) == 0x50) {
                pos += 8;
                break;
            }
            pos++;
        } while (pos < lim);
    }
    if (pos + 0x300 < size) {
        for (int k = 0; k < 0x100; k++) {
            pal[3 * k] = RB(data, pos + 3 * k) >> 2;
            pal[3 * k + 1] = RB(data, pos + 3 * k + 1) >> 2;
            pal[3 * k + 2] = RB(data, pos + 3 * k + 2) >> 2;
        }
        return 1;
    }
    return 0;
}
#else
int __cdecl lbm_extract_palette(int param_1, unsigned char *param_2, int param_3)
{
    unsigned char *pbVar1;
    unsigned char *pbVar2;
    unsigned char *pbVar3;
    unsigned char *pbVar4;
    unsigned char *pbVar5;
    unsigned char *pbVar6;
    pbVar5 = (unsigned char *)0;
    unsigned char *lim = param_2 - 3;
    if (lim != (unsigned char *)0) {
        do {
            if ((((pbVar5[param_1] == 0x43) && (pbVar5[param_1 + 1] == 0x4d)) && (pbVar5[param_1 + 2] == 0x41)) && (pbVar5[param_1 + 3] == 0x50)) {
                pbVar5 = pbVar5 + 8;
                break;
            }
            pbVar5 = pbVar5 + 1;
        } while (pbVar5 < lim);
    }
    pbVar1 = pbVar5 + 0x300;
    if (pbVar1 < param_2) {
        if (pbVar5 < pbVar1) {
            pbVar6 = pbVar5 + param_3;
            pbVar2 = pbVar5 + param_1 + 1;
            do {
                pbVar4 = pbVar6 + -LOM_P2I(pbVar5);
                pbVar3 = pbVar2 + 3;
                *pbVar4 = pbVar2[-1] >> 2;
                pbVar4[1] = *pbVar2 >> 2;
                pbVar4[2] = pbVar2[1] >> 2;
                pbVar6 = pbVar6 + 3;
                pbVar2 = pbVar3;
            } while (pbVar3 + (-1 - param_1) < pbVar1);
        }
        return 1;
    }
    return 0;
}
#endif
