#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g6sw.h"
#include "../../include/lom/types/army_unit.h"
struct Q {
    void imp_player_set_heading(int) __asm__("__ZN6G7Tr3b24mount_sprites_set_facingEi");
};
extern int *g_5ae970;
extern Map g_5ae958;
struct Self : Entity {
    void army_set_facing(int d);
};
void Self::army_set_facing(int d)
{
    int a, b;
    if (PF(this, int, 136) == d)
        return;
    if (PF(this, int, 2192) < PF(this, int, 2196) >> 1 && (flags & 0x10) && ((ArmyUnit *)this)->army_player_420580()) {
        a = g_5ae970[location * 8 + ((PF(this, int, 136) - 4) & 7)];
        b = g_5ae970[a * 8 + d];
        PF(this, int, 2192) = 0;
        if (((ArmyUnit *)this)->army_can_step_dir(a, d))
            g_5ae958.move_entity(this, location, b);
    }
    ((ArmyUnit *)this)->f4f5b70_call(d);
    ((Q *)&PF(this, char, 2224))->imp_player_set_heading(d);
    if (PF(this, G6Sw *, 2320))
        PF(this, G6Sw *, 2320)->imp_player_set_heading(d);
    G6Sw *r = PF(this, G6Sw *, 2336);
    int v = PF(this, int, 136);
    if (r)
        r->imp_player_set_heading(v);
    lom_cst(8, &(PF(this, int, 136)),  (d));
    on_place();
}
