#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
struct G3OVt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void go();
};
struct G3OSub {
    void f455850(int *, int *, int *, int *, int *) __asm__("__ZN8G3AArmy59army_get5EPiS0_S0_S0_S0_");
};
extern G3OSub g_5ae8e8;
extern GameState g_5aa12c;
extern unsigned char g_5ae935;
extern int g_5ae92c;
struct G3OGrid : Map {
    void city_gate_close();
};
void G3OGrid::city_gate_close()
{
    int local_14, local_10, local_c, local_8, local_4;
    if (g_5ae935 != 8 && g_5ae935 == 6) {
        g_5ae8e8.f455850(&local_10, &local_14, &local_c, &local_4, &local_8);
        int k = loc_index(local_10, local_14);
        int i = loc_find_id_of_class(k, 0);
        if (i == -1 || i == g_5ae92c) {
            if (local_c == 0 || local_c == 4) {
                k = loc_index(local_10 - 1, local_14);
                i = loc_find_id_of_class(k, 0);
                if (i != -1 && i != g_5ae92c) return;
                k = loc_index(local_10 + 1, local_14);
                i = loc_find_id_of_class(k, 0);
                if (i != -1 && i != g_5ae92c) return;
            } else {
                k = loc_index(local_10, local_14 - 1);
                i = loc_find_id_of_class(k, 0);
                if (i != -1 && i != g_5ae92c) return;
                k = loc_index(local_10 + 1, local_14 + 1);
                i = loc_find_id_of_class(k, 0);
                if (i != -1 && i != g_5ae92c) return;
            }
            ArmyUnit *o = g_5aa12c.find_unit(g_5ae92c, 0);
            if (o) {
                o->f41efa0(0xf);
                g_5ae935 = 7;
                ((G3OVt *)o)->go();
                touch_cells_456e70(local_10, local_14, local_c);
                cell_mask_edit_456670(local_10, local_14, local_c, 0);
            }
        }
    }
}
