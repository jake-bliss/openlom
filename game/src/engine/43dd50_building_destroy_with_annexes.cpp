#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct GS {
    Entity *find(int, int) __asm__("__ZN9GameState4findEii");
    void d(void *) __asm__("__lom_abi_d039191f69");
};
extern GS g_5aa12c;
struct Self {
    void building_destroy_with_annexes();
    int a() __asm__("__ZN4Self19building_find_childEv");
};
void Self::building_destroy_with_annexes()
{
    int r = a();
    if (r > -1)
        ((Self *)g_5aa12c.find(r, 2))->building_destroy_with_annexes();
    g_5aa12c.d(this);
}
