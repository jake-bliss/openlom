#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/hud_time.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
struct D3Sf {
    lom_iptr a0;
    int w;
    int lom_sp0;
    int h;
    int lom_sp1;
    int pitch;
};
#define SURF_T D3Sf
#define SF_BASE(p) ((p)->a0)
#define SF_W(p) ((p)->w)
#define SF_H(p) ((p)->h)
#define SF_PITCH(p) ((p)->pitch)
#define GB 0x10
#define GLR_A1_SET(g) (*(int *)GLR(g, 4) = 1)
#define GLR(g, o) ((char *)this + (g) * 0x1c + GB + (o))
#else
#define SURF_T int
#define SF_BASE(p) (*(p))
#define SF_W(p) ((p)[1])
#define SF_H(p) ((p)[2])
#define SF_PITCH(p) ((p)[3])
#define GB 0x10
#define GLR_A1_SET(g) (*(int **)GLR(g, 4) = *(int **)this)
#define GLR(g, o) ((char *)this + (g) * 0x1c + GB + (o))
#endif
struct D3Bb47eb90 {
    SURF_T *surf;
    int w;
    int h;
    void font_measure_glyph(unsigned param_1, int param_2, int param_3);
};
void D3Bb47eb90::font_measure_glyph(unsigned param_1, int param_2, int param_3)
{
    SURF_T *piVar1;
    int iVar2;
    int iVar3;
    char *pcVar4;
    unsigned uVar5;
    int iVar6;
    int iVar7;
    char cVar8;
    lom_iptr iVar9;
    int iVar10;
    int local_18;
    int local_14;
    piVar1 = surf;
    if (piVar1 != 0) {
        iVar6 = w;
        local_14 = h;
        iVar2 = SF_PITCH(piVar1);
        if (SF_W(piVar1) < iVar6 + param_2)
            iVar6 = SF_W(piVar1) - param_2;
        if (SF_H(piVar1) < local_14 + param_3)
            local_14 = SF_H(piVar1) - param_3;
        if (-1 < param_2 && -1 < param_3 && 0 < iVar6 && 0 < local_14) {
            iVar7 = iVar2 * param_3;
            local_18 = 0;
            cVar8 = 0;
            iVar9 = 0;
            if (0 < iVar6) {
                do {
                    iVar9 = local_18;
                    if (cVar8 != 0)
                        break;
                    iVar9 = local_14 - 1;
                    if (-1 < iVar9) {
                        pcVar4 = LOM_I2P(char *, iVar2 * iVar9 + param_2 + iVar7 + SF_BASE(piVar1) + local_18);
                        do {
                            if (cVar8 != 0)
                                break;
                            cVar8 = *pcVar4;
                            iVar9 = iVar9 - 1;
                            pcVar4 = pcVar4 - iVar2;
                        } while (-1 < iVar9);
                    }
                    iVar9 = local_18 + 1;
                    local_18 = iVar9;
                } while (iVar9 < iVar6);
            }
            uVar5 = param_1 & 0xff;
            *((char *)this + ((lom_ix((uVar5) * 0x1c) - 0) / 28 * 28 + 4) + 0x10 + (0x18)) = (char)iVar9 - 1;
            cVar8 = 0;
            iVar6 = iVar6 - 1;
            iVar9 = iVar6;
            while (-1 < iVar9 && cVar8 == 0) {
                iVar10 = local_14 - 1;
                cVar8 = 0;
                if (-1 < iVar10) {
                    pcVar4 = LOM_I2P(char *, iVar2 * iVar10 + SF_BASE(surf) + param_2 + iVar7 + iVar9);
                    do {
                        if (cVar8 != 0)
                            break;
                        cVar8 = *pcVar4;
                        iVar10 = iVar10 - 1;
                        pcVar4 = pcVar4 - iVar2;
                    } while (-1 < iVar10);
                }
                iVar9 = iVar9 - 1;
            }
            *((char *)this + ((lom_ix((uVar5) * 0x1c) - 0) / 28 * 28 + 4) + 0x10 + (0x1a)) = (char)iVar9 + 2;
            iVar10 = 0;
            cVar8 = 0;
            iVar9 = SF_BASE(surf) + param_2 + iVar7;
            if (0 < local_14) {
                do {
                    iVar3 = iVar6;
                    if (cVar8 != 0)
                        break;
                    while (-1 < iVar3 && cVar8 == 0) {
                        cVar8 = *LOM_I2P(char *, iVar3 + iVar9);
                        iVar3 = iVar3 - 1;
                    }
                    iVar10 = iVar10 + 1;
                    iVar9 = iVar9 + iVar2;
                } while (iVar10 < local_14);
            }
            *((char *)this + ((lom_ix((uVar5) * 0x1c) - 0) / 28 * 28 + 4) + 0x10 + (0x19)) = (char)iVar10 - 1;
            cVar8 = 0;
            local_14 = local_14 - 1;
            if (-1 < local_14) {
                iVar9 = iVar2 * local_14 + SF_BASE(surf) + param_2 + iVar7;
                do {
                    iVar7 = iVar6;
                    if (cVar8 != 0)
                        break;
                    while (-1 < iVar7 && cVar8 == 0) {
                        cVar8 = *LOM_I2P(char *, iVar7 + iVar9);
                        iVar7 = iVar7 - 1;
                    }
                    local_14 = local_14 - 1;
                    iVar9 = iVar9 - iVar2;
                } while (-1 < local_14);
            }
            *((char *)this + ((lom_ix((uVar5) * 0x1c) - 0) / 28 * 28 + 4) + 0x10 + (0x1b)) = (char)local_14 + 2;
            (*(int *)((char *)this + ((lom_ix((uVar5) * 0x1c) - 0) / 28 * 28 + 4) + 0x10 + (4)) = 1);
            *(unsigned *)((char *)this + ((lom_ix((uVar5) * 0x1c) - 0) / 28 * 28 + 4) + 0x10 + (8)) = param_2 + (unsigned)*(unsigned char *)((char *)this + ((lom_ix((uVar5) * 0x1c) - 0) / 28 * 28 + 4) + 0x10 + (0x18));
            *(unsigned *)((char *)this + ((lom_ix((uVar5) * 0x1c) - 0) / 28 * 28 + 4) + 0x10 + (0xc)) = param_3 + (unsigned)*(unsigned char *)((char *)this + ((lom_ix((uVar5) * 0x1c) - 0) / 28 * 28 + 4) + 0x10 + (0x19));
            *(unsigned *)((char *)this + ((lom_ix((uVar5) * 0x1c) - 0) / 28 * 28 + 4) + 0x10 + (0x10)) = (unsigned)*(unsigned char *)((char *)this + ((lom_ix((uVar5) * 0x1c) - 0) / 28 * 28 + 4) + 0x10 + (0x1a)) - (unsigned)*(unsigned char *)((char *)this + ((lom_ix((uVar5) * 0x1c) - 0) / 28 * 28 + 4) + 0x10 + (0x18));
            *(unsigned *)((char *)this + ((lom_ix((uVar5) * 0x1c) - 0) / 28 * 28 + 4) + 0x10 + (0x14)) = (unsigned)*(unsigned char *)((char *)this + ((lom_ix((uVar5) * 0x1c) - 0) / 28 * 28 + 4) + 0x10 + (0x1b)) - (unsigned)*(unsigned char *)((char *)this + ((lom_ix((uVar5) * 0x1c) - 0) / 28 * 28 + 4) + 0x10 + (0x19));
        }
    }
}
