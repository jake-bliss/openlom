#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
struct __attribute__((aligned(8))) D2Ri {
    char p00[0x3c0];
    char lom_gap_0[100]; int a3c0[5];
    int a3d4[5];
    void release5();
};
void D2Ri::release5()
{
    G8Ob *o;
    o = ((G8Im *)&imp_table)->graphic_get_imp(a3c0[0]);
    if (o != 0) {
        o->imp_free();
        ((G8Ra *)&g_584ae8)->f4f6670(o);
    }
    a3d4[0] = -1;
    o = ((G8Im *)&imp_table)->graphic_get_imp(a3c0[1]);
    if (o != 0) {
        o->imp_free();
        ((G8Ra *)&g_584ae8)->f4f6670(o);
    }
    a3d4[1] = -1;
    o = ((G8Im *)&imp_table)->graphic_get_imp(a3c0[2]);
    if (o != 0) {
        o->imp_free();
        ((G8Ra *)&g_584ae8)->f4f6670(o);
    }
    a3d4[2] = -1;
    o = ((G8Im *)&imp_table)->graphic_get_imp(a3c0[3]);
    if (o != 0) {
        o->imp_free();
        ((G8Ra *)&g_584ae8)->f4f6670(o);
    }
    a3d4[3] = -1;
    o = ((G8Im *)&imp_table)->graphic_get_imp(a3c0[4]);
    if (o != 0) {
        o->imp_free();
        ((G8Ra *)&g_584ae8)->f4f6670(o);
    }
    a3d4[4] = -1;
}
