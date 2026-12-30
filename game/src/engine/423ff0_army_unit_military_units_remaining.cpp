#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#ifdef __LP64__
struct G1CSlotM {
    int w[19];
    int unit_figure_count() __asm__("__ZN5G12Sl17unit_figure_countEv");
};
extern "C" int _ZN8G1CArmyC34army_unit_military_units_remainingEi(G1CArmyC *a, int i);
extern "C" int _ZN8G1CArmyC34army_unit_military_units_remainingEi(G1CArmyC *a, int i)
{
    return ((G1CSlotM *)&a->slots[i])->unit_figure_count();
}
#else
struct G1CSlotM {
    int w[19];
    void unit_figure_count();
};
void G1CArmyC::army_unit_military_units_remaining(int i)
{
    ((G1CSlotM *)&slots[i])->unit_figure_count();
}
#endif
