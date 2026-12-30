#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/lp64.h"
extern int g_555728;
extern int champion_brain_army_id;
extern int g_555734;
extern int g_578138;
void G1CNodeC::champion_brain_run(GameScript *vm, Entity *e, int p3)
{
    g_555728 = f04;
    g_578138 = 0;
    if (e == 0) {
        champion_brain_army_id = -1;
        g_555734 = -1;
    } else {
        champion_brain_army_id = lom_cld(8, &(e->id));
        g_555734 = p3;
        f48 = lom_cld(8, &(e->id));
    }
    for (int i = cnt - 1; i >= 0; i--) {
        int v = arr[i];
        VM_PUSH_LOCALVAL(vm, 1, v);
    }
    vm->exec_checked(c14, LOM_SVSTORED(c18), -cnt);
    g_555728 = -1;
    champion_brain_army_id = -1;
    g_555734 = -1;
}
