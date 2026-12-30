#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct BldgI {
    void building_init_fields();
};
void BldgI::building_init_fields()
{
    lom_cst(8, &((*(int *)((char *)this + (8)))),  (2));
    EF(int, 288) = -1;
    EF(char, 160) = 0;
    EF(short, 168) = 0;
    lom_cst(8, &((*(int *)((char *)this + (176)))),  (0));
    lom_cst(8, &((*(int *)((char *)this + (184)))),  (0));
    EF(short, 162) = 0;
    lom_cst(8, &((*(int *)((char *)this + (96)))),  (0));
    lom_cst(8, &((*(int *)((char *)this + (144)))),  (0));
    lom_cst(8, &((*(int *)((char *)this + (208)))),  (0));
    lom_cst(8, &((*(int *)((char *)this + (216)))),  (0));
    lom_cst(8, &((*(int *)((char *)this + (224)))),  (0));
    lom_cst(8, &((*(int *)((char *)this + (232)))),  (0));
    lom_cst(8, &((*(int *)((char *)this + (152)))),  (-1));
    lom_cst(8, &((*(int *)((char *)this + (200)))),  (0));
    lom_cst(8, &((*(int *)((char *)this + (240)))),  (-1));
    lom_cst(8, &((*(int *)((char *)this + (248)))),  (-1));
    lom_cst(8, &((*(int *)((char *)this + (256)))),  (-1));
    lom_cst(8, &((*(int *)((char *)this + (264)))),  (-1));
    lom_cst(8, &((*(int *)((char *)this + (272)))),  (0));
    lom_cst(8, &((*(int *)((char *)this + (280)))),  (0));
    lom_cst(8, &((*(int *)((char *)this + (136)))),  (0));
}
