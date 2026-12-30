#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/bldg_unit.h"
struct Self : BldgUnit {
    void bldg_link_43d490(Entity *e);
    Entity *a() __asm__("__ZN4Self17bldg_get78_43dbb0Ev");
    Entity *b() __asm__("__ZN4Self17bldg_get7c_43dbd0Ev");
};
void Self::bldg_link_43d490(Entity *e)
{LOM_UNSHIFTED("src/eng/4225a0_army_enter_site.cpp: view parted flow: A:__ZN4Self16bldg_link_43d490EP6Entity:t + 0x0 as A:__ZN3Cty3ownEv:t"); LOM_UNSHIFTED("src/eng/43d490_bldg_link_43d490.cpp: view parted pointee: T:City#f88136bb + 0x0 as A:__ZN4Self16bldg_link_43d490EP6Entity:t"); LOM_UNSHIFTED("src/eng/45d2e0_combat_setup_battle.cpp: view parted flow: T:BQ@src/eng/45d2e0_combat_setup_battle.cpp + 0x0 as A:__ZN4Self16bldg_link_43d490EP6Entity:t"); LOM_UNSHIFTED("src/eng/487d50_army_reenter_building.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as A:__ZN4Self16bldg_link_43d490EP6Entity:t");
    if (f58 == 0xd) {
        Entity *s = a();
        Entity *t = b();
        if (s) {
            if (e->get_link() == s->get_link()) {
                lom_cst(8, &(f80),  (lom_cld(8, &(s->id))));
                return;
            }
        }
        if (t) {
            if (e->get_link() == t->get_link()) {
                lom_cst(8, &(f80),  (lom_cld(8, &(t->id))));
                return;
            }
        }
        lom_cst(8, &(f80),  (-1));
    }
}
