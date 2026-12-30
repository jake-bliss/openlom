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
struct __attribute__((aligned(8))) G11La : ArmyUnit {
    void f4176d0(int x) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
};
struct G11Lb {
    G11La *f485080(int id, int k) __asm__("__ZN9GameState11lookup_armyEii");
    int army_toggle_detect_mode(int *p);
};
int G11Lb::army_toggle_detect_mode(int *p)
{
    G11La *a = f485080(*p, 0x2f);
    if (a == 0)
        return 0;
    a->f4176d0(0);
    unsigned f = a->flags;
    if ((f & 0x40000000) != 0) {
        lom_cst(8, &(a->flags),  (f & 0xbfffffff));
        return 1;
    }
    lom_cst(8, &(a->flags),  (f | 0x40000000));
    return 1;
}
