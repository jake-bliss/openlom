#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Q {
    int a() __asm__("__ZN5G7Tr317mount_sprites_anyEv");
    int b(int) __asm__("__ZN4Cls712cls7_nonnullEPv");
    void c(int) __asm__("__ZN4G6Sw23imp_player_set_sequenceEi");
};
struct ArmyH : ArmyA {
    void army_tu_411b50(int a);
};
void ArmyH::army_tu_411b50(int a)
{
    if (PF(this, Q *, 2320) != 0) {
        if (((Q *)&PF(this, char, 2224))->a())
            PF(this, Q *, 2320)->c(((Q *)this)->b(a));
        else
            PF(this, Q *, 2320)->c(a);
    }
}
