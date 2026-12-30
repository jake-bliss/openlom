#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int current_player; extern long g_5ae94c;
struct C4f7770 : Entity {
    char pad[0x68 - 0x4c];
    int f68;
    void m() __asm__("__ZN7V45049014city_tu_450490Ev");
};
struct T4f7770 : EntityTable {
    void fn_4f7770();
};
void T4f7770::fn_4f7770()
{LOM_UNSHIFTED("src/eng/4f7770_fn_4f7770.cpp: view parted base: T:C4f7770@src/eng/4f7770_fn_4f7770.cpp + 0x0 as T:Entity@src/eng/4f7770_fn_4f7770.cpp");
    for (int i = first_dynamic; i <= max_used; i++) {
        C4f7770 *e = (C4f7770 *)slots[i];
        if (e != 0 && e->class_id == 3 && e->f68 == current_player)
            e->m();
    }
    g_5ae94c = 0;
}
