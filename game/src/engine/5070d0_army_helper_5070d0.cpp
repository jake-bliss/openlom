#include "../../include/lom/unit.h"
extern int combat_attacker_player, combat_defender_player;
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/entity.h"
#include "../../include/lom/types/army_unit.h"
struct __attribute__((aligned(8))) T5070d0 : ArmyUnit {
    void a() __asm__("__ZN4Self18army_helper_506ec0Ev");
    int b() __asm__("__ZN1S1fEv$0add5e03");
    int c() __asm__("__ZN5G11Af25army_is_moving_stealthilyEv");
    int d() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    void e(int) __asm__("__ZN5G11Ha25army_flag29_spread_506fb0Ei");
    void army_helper_5070d0();
};
void T5070d0::army_helper_5070d0()
{
    a();
    if (b() > 0 && c() != 0) {
        if (d() == 0) {
            e(0);
            return;
        }
        int pl = combat_attacker_player;
        if (owner == pl)
            pl = combat_defender_player;
        if ((1 << pl) & f5cc) {
            e(0);
            return;
        }
        f5cc |= 1 << pl;
        e(1);
    }
}
