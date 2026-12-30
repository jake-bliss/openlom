#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Msg {
    int id, f4;
};
struct Ent {
    int a(Entity *, int) __asm__("__ZN2Ar15army_enter_siteEPS_i");
};
struct Self : GameState {
    int army_tu_4223f0(Msg *m);
    Ent *l(int, int) __asm__("__ZN9GameState11lookup_armyEii");
};
int Self::army_tu_4223f0(Msg *m)
{LOM_UNSHIFTED("src/eng/4223f0_army_tu_4223f0.cpp: view parted flow: V:__ZN4Self14army_tu_4223f0EP3Msg:e:51487@src/eng/4223f0_army_tu_4223f0.cpp + 0x0 as A:__ZN4Self16bldg_link_43d490EP6Entity:t"); LOM_UNSHIFTED("src/eng/4223f0_army_tu_4223f0.cpp: view parted flow: V:__ZN4Self14army_tu_4223f0EP3Msg:e~2:51487@src/eng/4223f0_army_tu_4223f0.cpp + 0x0 as A:__ZN4Self16bldg_link_43d490EP6Entity:t"); LOM_UNSHIFTED("src/eng/4223f0_army_tu_4223f0.cpp: view parted flow: V:__ZN4Self14army_tu_4223f0EP3Msg:e~3:51487@src/eng/4223f0_army_tu_4223f0.cpp + 0x0 as A:__ZN4Self16bldg_link_43d490EP6Entity:t");
    Ent *a = l(m->id, 0x2f);
    if (!a)
        return 0;
    Entity *e = find(m->f4, 2);
    if (!e) {
        e = find(m->f4, 3);
        if (!e) {
            e = find(m->f4, 1);
            if (!e)
                return 0;
        }
    }
    return a->a(e, 1);
}
