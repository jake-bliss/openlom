#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
#include "../../include/lom/types/army_unit.h"
struct G1BQ {
    int f4072f0(ArmyUnit *) __asm__("__ZN6G1AM7324army_nearest_retreat_locEP6Entity");
};
struct G1BT {
    char p00[0x482c];
    int army_command_flee(int a);
};
int G1BT::army_command_flee(int a)
{
    ArmyUnit *o = g_state.find_unit(a, 0);
    if (o != 0 && !o->f407d50()) {
        int r = ((G1BQ *)((char *)this + (29616)))->f4072f0(o);
        if (r != -1) {
            o->command_arg = (short)r;
            o->command = 0x11;
            o->fc1 = 0;
            return 1;
        }
    }
    return 0;
}
