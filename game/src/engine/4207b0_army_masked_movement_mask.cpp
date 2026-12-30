#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g11id.h"
struct ArmyH : ArmyA {
    unsigned army_masked_movement_mask(unsigned mask);
};
unsigned ArmyH::army_masked_movement_mask(unsigned mask)
{
    int sumA = 0;
    int sumB = 0;
    int cntA = 0;
    int cntB = 0;
    int cntC = 0;
    int i = 0;
    if (this->unit_count > 0) {
        char *p = (char *)this + (384);
        do {
            if ((mask & (1 << i)) != 0) {
                if (((G11Id *)p)->f521e30() != 0)
                    sumA += ((G11Id *)p)->f521e90();
                else
                    cntA++;
                if (((G11Id *)p)->f521e70() != 0) {
                    sumB += ((G11Id *)p)->f521e90();
                    if (((G11Id *)p)->f521e50() == 0)
                        cntC++;
                } else if (((G11Id *)p)->f521e30() == 0) {
                    cntB++;
                }
            }
            i++;
            p += (120);
        } while (i < this->unit_count);
    }
    unsigned r = 0;
    if (cntA <= sumA)
        r = 0x100000;
    if (cntB <= sumB)
        r |= 0x80000;
    if (cntC == 0)
        r |= 0x40000;
    return r;
}
