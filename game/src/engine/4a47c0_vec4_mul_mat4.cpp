#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
void __cdecl vec4_mul_mat4(float *param_1, lom_iptr param_2, float *param_3)
{
    float fVar1;
    float fVar2;
    float fVar3;
    float *pfVar4;
    float *pfVar5;
    int iVar6;
    int iVar7;
    lom_iptr iVar8;
    iVar7 = 4;
    iVar8 = param_2 - LOM_P2I(param_3);
    do {
        iVar6 = 4;
        pfVar5 = param_1;
        fVar3 = flt_zero;
        pfVar4 = LOM_I2P(float *, iVar8 + LOM_P2I(param_3));
        do {
            fVar1 = *pfVar4;
            fVar3 = fVar1 * *pfVar5 + fVar3;
            pfVar4 = (LOM_UNSHIFTED("src/eng/4a47c0_vec4_mul_mat4.cpp:23: +: object of unknown layout"), pfVar4 + 4);
            pfVar5 = pfVar5 + 1;
            iVar6 = iVar6 + -1;
        } while (iVar6 != 0);
        *param_3 = fVar3;
        param_3 = param_3 + 1;
        iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
}
