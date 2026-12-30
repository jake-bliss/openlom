#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap228.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/uslot.h"
struct Q {
    void a() __asm__("__ZN5G12St17unit_slot_releaseEv");
    void b() __asm__("__ZN5G7Tri18mount_sprites_freeEv");
    void c() __asm__("__ZN6G1DImp11fx_set_freeEv");
};
struct ArmyH : ArmyA {
    void army_tu_411760();
};
void ArmyH::army_tu_411760()
{LOM_UNSHIFTED("src/eng/411760_army_tu_411760.cpp: view unknown step: A:__ZN5ArmyH14army_tu_411760Ev:t + 0x0 as A:__ZN5G12St17unit_slot_releaseEv:t");
    volatile int saved = this->unit_count;
    for (int i = 0; i < 15; i++)
        ((Q *)&PF(this, char, LOM_USLOTF(i, 0xc4)))->a();
    if (PF(this, AuxBase *, 88) != 0) {
        lom_delete(PF(this, AuxBase *, 88));
        PF(this, AuxBase *, 88) = 0;
    }
    if (PF(this, AuxBase *, 2320) != 0) {
        lom_delete(PF(this, AuxBase *, 2320));
        PF(this, AuxBase *, 2320) = 0;
    }
    if (PF(this, AuxBase *, 2336) != 0) {
        lom_delete(PF(this, AuxBase *, 2336));
        PF(this, AuxBase *, 2336) = 0;
    }
    ((Q *)&PF(this, char, 2224))->b();
    ((Q *)&PF(this, char, 2248))->c();
    lom_cst(8, &(this->unit_count),  (0));
}
