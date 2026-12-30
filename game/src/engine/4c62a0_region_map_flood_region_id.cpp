#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
int G9Tm::region_map_flood_region_id(int *param_1, char param_2)
{
    unsigned char bVar2;
    int iVar3;
    unsigned uVar4;
    int *piVar5;
    int *piVar6;
    int *piVar7;
    int local_4;

    local_4 = 1;
    iVar3 = (int)param_1 * 6;
    a0[iVar3] = param_2;
    a0[1 + iVar3] = (a0[1 + iVar3] & 1) | 2;
    piVar6 = param_1;
    param_1 = LOM_I2P(int *, f1b4);
    do {
        piVar7 = (int *)0xffffffff;
        iVar3 = 0;
        do {
            uVar4 = f4c60f0((int)piVar6, iVar3);
            if (uVar4 != 0) {
                piVar5 = (int *)(uVar4 + (int)piVar6);
                if (piVar7 == (int *)0xffffffff) {
                    bVar2 = a0[1 + (int)piVar5 * 6];
                    if (((bVar2 & 4) != 0) || ((bVar2 & 2) == 0)) {
                        piVar7 = piVar5;
                    }
                } else if ((a0[1 + (int)piVar5 * 6] & 6) == 0) {
                    *param_1 = (int)piVar5;
                    unsigned char *pbVar1 = (unsigned char *)(a0 + 1 + (int)piVar5 * 6);
                    param_1 = param_1 + 1;
                    *pbVar1 = *pbVar1 | 4;
                }
            }
            iVar3 = iVar3 + 2;
        } while (iVar3 < 8);
        piVar6 = piVar7;
        if (piVar7 == (int *)0xffffffff) {
            piVar6 = LOM_I2P(int *, f1b4);
            piVar7 = piVar6;
            for (; piVar6 < param_1; piVar6 = piVar6 + 1) {
                if ((a0[1 + *piVar6 * 6] & 4) != 0) {
                    *piVar7 = *piVar6;
                    piVar7 = piVar7 + 1;
                }
            }
            if (piVar7 == LOM_I2P(int *, f1b4)) {
                return local_4;
            }
            piVar6 = (int *)*LOM_I2P(int *, f1b4);
            param_1 = piVar7;
        }
        iVar3 = (int)piVar6 * 6;
        a0[1 + iVar3] = (a0[1 + iVar3] & 1) | 2;
        a0[iVar3] = param_2;
        local_4 = local_4 + 1;
    } while (1);
}
