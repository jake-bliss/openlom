#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
void __cdecl mat4_mul(float *param_1, float *param_2, lom_iptr param_3)
{
    float fVar1;
    float fVar2;
    float fVar3;
    float *pfVar4;
    float *pfVar5;
    int iVar6;
    lom_iptr iVar7;
    float *pfVar8;
    int iVar9;
    float *pfVar10;
    float *pfVar11;
    pfVar11 = param_1;
    iVar7 = param_3 - (lom_iptr)param_1;
    param_1 = (float *)0x4;
    do {
        pfVar8 = (float *)(iVar7 + (lom_iptr)pfVar11);
        iVar9 = 4;
        pfVar10 = param_2;
        do {
            iVar6 = 4;
            pfVar4 = pfVar10;
            pfVar5 = pfVar11;
            fVar3 = flt_zero;
            do {
                fVar1 = *pfVar5;
                fVar3 = fVar1 * *pfVar4 + fVar3;
                pfVar4 = pfVar4 + 4;
                pfVar5 = pfVar5 + 1;
                iVar6 = iVar6 + -1;
            } while (iVar6 != 0);
            *pfVar8 = fVar3;
            pfVar10 = pfVar10 + 1;
            pfVar8 = (LOM_UNSHIFTED("src/eng/4a4750_mat4_mul.cpp:37: +: object of unknown layout"), pfVar8 + 1);
            iVar9 = iVar9 + -1;
        } while (iVar9 != 0);
        pfVar11 = pfVar11 + 4;
        param_1 = (float *)((int)param_1 + -1);
    } while (param_1 != (float *)0x0);
}
