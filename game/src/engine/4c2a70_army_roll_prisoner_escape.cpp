#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
struct UnitK {
    int f4c1d30() __asm__("__ZN5G8Ent7f4c1d30Ev");
    int f506010(int) __asm__("__ZN5G11Ar16army_thief_levelEi");
    int f522870() __asm__("__ZN5G11Sc16army_total_levelEv");
};
struct StK {
    UnitK *f485080(int, int) __asm__("__ZN9GameState11lookup_armyEii");
    void army_send_free_prisoners(int, int, int, int) __asm__("__lom_abi_74732babb2");
    void army_send_execute_prisoners(int, int) __asm__("__ZN5G8Gst27army_send_execute_prisonersEii");
    void f4c1120(int) __asm__("__ZN3Q4c18army_helper_4c1120Ei");
};
extern StK g_5aa12c;
extern "C" int __cdecl rand(void);
struct Self : ArmyUnit {
    int army_roll_prisoner_escape();
};
static int dflt(int lvl)
{
    if (lvl < 5)
        return 1;
    return (((8 < lvl) - 1) & 0xfffffffd) + 5;
}
int Self::army_roll_prisoner_escape()
{
    if (army_is_prisoner() == 0)
        return 0;
    if (f5bc > 0)
        return 0;
    UnitK *u = g_5aa12c.f485080(f5b0, 0x2f);
    if (u != 0 && u->f4c1d30() != 0)
        return 0;
    int base = u->f506010(0);
    unsigned mask = 0;
    int k = 0;
    Slot4c *slot = slots;
    while (k < unit_count) {
        if (slot->f521e00() != 0) {
            int kind = slot->f525fc0();
            int lvl = slot->f5228b0(id, k);
            int b = u->f522870();
            int r = 0;
            if (kind == 0 || kind == 1) {
                int d = 10 - lvl;
                if (d < 1 || f5c0 % d == 0) {
                    r = (lvl - b) * 10;
                    if (r <= 0)
                        r = dflt(lvl);
                }
            } else if (kind == 2) {
                int d = 7 - lvl;
                if (!(d > 0 && f5c0 % d != 0)) {
                    r = (base + lvl) * 5 - b;
                    if (r <= 0)
                        r = dflt(lvl);
                }
            }
            if (r > 0 && rand() % 100 <= r)
                mask |= 1 << (k & 0x1f);
        }
        k++;
        slot++;
    }
    if (mask != 0) {
        g_5aa12c.army_send_free_prisoners(id, mask, -1, 1);
        return 1;
    }
    if (army_tu_416a30() != 0) {
        g_5aa12c.army_send_execute_prisoners(f5b0, id);
        return 0;
    }
    g_5aa12c.f4c1120(id);
    return 0;
}
