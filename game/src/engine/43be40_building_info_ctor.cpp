#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int building_info_memory_bytes;
struct BldgJ {
    BldgJ *building_info_ctor();
};
BldgJ *BldgJ::building_info_ctor()
{
    building_info_memory_bytes += 0x58;
    EF(short, 72) = 0;
    EF(int, 76) = 0;
    EF(int, 80) = 0;
    lom_cst(8, &((*(int *)((char *)this + (0)))),  (0));
    lom_cst(8, &((*(int *)((char *)this + (88)))),  (0));
    EF(int, 124) = -1;
    EF(int, 128) = -1;
    lom_cst(8, &((*(int *)((char *)this + (56)))),  (0));
    EF(int, 48) = 4;
    return this;
}
