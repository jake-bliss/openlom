#include "../../include/lom/unit.h"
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
struct __attribute__((aligned(8))) G11Ea : ArmyUnit {
    unsigned f506100() __asm__("__ZN5G11Af25army_is_moving_stealthilyEv");
    void f506fb0(int x) __asm__("__ZN5G11Ha25army_flag29_spread_506fb0Ei");
    int army_has_prisoners() __asm__("__ZN5G8Ent18army_has_prisonersEv");
};
struct G11Eb {
    G11Ea *f4f6000(int i) __asm__("__ZN11EntityTable3getEi");
};
struct G11Ec {
    G11Ea *f482ac0(int a, int b) __asm__("__ZN9GameState4findEii");
};
extern int map_entity_high_index;
extern int g_5ae998;
extern G11Eb map_entity_table;
extern G11Ec g_5aa12c;
struct __attribute__((aligned(8))) G11Ed {
    char p[0x15a8];
    char lom_gap_0[328]; int owner;
    void army_flag29_scan_506e30();
};
void G11Ed::army_flag29_scan_506e30()
{
    int hi = map_entity_high_index;
    int o = owner;
    for (int i = g_5ae998; i <= hi; i++) {
        G11Ea *a = map_entity_table.f4f6000(i);
        if (a != 0 && a->class_id == 0 && a->owner == o && a->f506100() != 0) {
            a->f5cc = 0xffff;
            a->f506fb0(0);
            if (a->army_has_prisoners() != 0) {
                G11Ea *b = g_5aa12c.f482ac0(a->f5b4, 0);
                if (b != 0)
                    b->f5cc = a->f5cc;
            }
        }
    }
}
