#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
G7Mp::G7Mp()
{
    g_5838a4 += 0x308;
    lom_cst(8, &(f54),  (0));
    lom_cst(8, &(f5c),  (0));
    f60 = 0;
    lom_cst(8, &(f58),  (0));
    lom_cst(8, &(f64),  (0));
    f6c = 0;
    f70 = 0;
    f68 = 0;
    lom_cst(8, &(f18),  (0));
    *(float *)&fc = 1.0f;
    f14 = 1;
    f0 = 1;
    f8 = 0;
    lom_cst(8, &(f48),  (0x80));
    lom_cst(8, &(f4c),  (0x3f));
    lom_cst(8, &(f50),  (3));
    f4 = 1;
    lom_cst(8, &(fa8),  (0L));
    lom_cst(8, &(fac),  (0L));
    *(float *)&f274 = 0.09375f;
    map_path_init();
    f2e4 = 0;
    lom_cst(8, &(f2d0),  (0));
    lom_cst(8, &(f2d8),  (0));
    f2cc = -1;
    *(float *)&f2e0 = 45.0f;
}
