#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
struct G1BCmb {
    void army_send_stealth_mode(int, int) __asm__("__lom_abi_9cee52ad07");
};
extern G1BCmb g_5aa12c;
void __stdcall army_set_stealth_mode(int a, int b)
{
    if (b != 0)
        g_5aa12c.army_send_stealth_mode(a, 1);
    else
        g_5aa12c.army_send_stealth_mode(a, 2);
}
