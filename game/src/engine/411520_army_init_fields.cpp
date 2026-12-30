#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct ArmyI : ArmyA {
    void army_init_fields();
};
void ArmyI::army_init_fields()
{
    lom_cst(8, &(class_id),  (0));
    lom_cst(8, &(owner),  (-1));
    lom_cst(8, &(unit_count),  (0));
    lom_cst(8, &(f50),  (0));
    EF(int, 2200) = 2;
    lom_cst(8, &(f24),  (2));
    lom_cst(8, &((*(int *)((char *)this + (136)))),  (4));
    EF(int, 2192) = 0;
    EF(int, 2196) = 0;
    lom_cst(8, &((*(int *)((char *)this + (2184)))),  (-1));
    lom_cst(8, &((*(int *)((char *)this + (200)))),  (1));
    lom_cst(8, &((*(int *)((char *)this + (208)))),  (-1));
    lom_cst(8, &((*(int *)((char *)this + (224)))),  (-1));
    EF(char, 232) = 0;
    EF(int, 2356) = 0x3fc00000;
    EF(int, 2344) = 0x3fc00000;
    EF(int, 2348) = 0x3fc00000;
    EF(char, 376) = 0;
    lom_cst(8, &((*(int *)((char *)this + (168)))),  (0x40000));
    lom_cst(8, &((*(int *)((char *)this + (176)))),  (0));
    EF(int, 184) = 0;
    EF(int, 188) = 0;
    EF(int, 192) = 0;
    lom_cst(8, &((*(int *)((char *)this + (2320)))),  (0));
    EF(int, 2328) = 0;
    EF(int, 2352) = 0;
    lom_cst(8, &((*(int *)((char *)this + (2336)))),  (0));
    EF(int, 2208) = -1;
    EF(int, 2212) = -1;
    lom_cst(8, &((*(int *)((char *)this + (2368)))),  (-1));
    EF(int, 2376) = -1;
    EF(int, 2380) = -1;
    EF(int, 2384) = 0;
    EF(int, 2388) = 0;
    EF(int, 2392) = 0;
    EF(char, 2396) = 0;
    EF(int, 2400) = 0;
    EF(char, 2360) = -1;
    EF(int, 2204) = 0;
    EF(int, 2408) = 0;
}
