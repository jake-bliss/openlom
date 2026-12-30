#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g6sw.h"
struct Q {
    void imp_player_set_heading(int) __asm__("__ZN6G7Tr3b24mount_sprites_set_facingEi");
};
struct ArmyH : Entity {
    void army_turn_toward(int d);
};
void ArmyH::army_turn_toward(int d)
{
    int cur;
    if (d == (cur = (lom_cld(8, &PF(this, int, 136)))))
        return;
    int diff = (d - cur) & 7;
    int n;
    if ((char)diff > 3)
        n = cur - 1;
    else
        n = cur + 1;
    n &= 7;
    this->f4f5b70_call(n);
    ((Q *)&PF(this, char, 2224))->imp_player_set_heading(n);
    if (PF(this, G6Sw *, 2320))
        PF(this, G6Sw *, 2320)->imp_player_set_heading(n);
    if (PF(this, G6Sw *, 2336))
        PF(this, G6Sw *, 2336)->imp_player_set_heading(n);
    lom_cst(8, &(PF(this, int, 136)),  (n));
}
