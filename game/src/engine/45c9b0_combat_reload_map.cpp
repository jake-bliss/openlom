#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
struct G3MSub4d4c {
    void tick_alarm_list_run(GameScript *vm, unsigned v, int one) __asm__("__ZN8G1BListA19tick_alarm_list_runEPvjj");
};
struct __attribute__((aligned(8))) G3MCombat9b0 {
    char p0[0x4d4c];
    char lom_gap_0[11524]; G3MSub4d4c s4d4c;
    char p4d4d[0x5008 - 0x4d4d];
    char lom_gap_1[132]; unsigned f5008;
    void f45c9e0() __asm__("__ZN4E1Cb13combat_reloadEv");
    void combat_reload_map();
};
void G3MCombat9b0::combat_reload_map()
{
    s4d4c.tick_alarm_list_run(g_vm_5a7b78, f5008, 1);
    f45c9e0();
}
