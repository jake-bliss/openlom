#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
void G1DNode::art_node_run_script(int a, int b, unsigned c, int *d)
{
    if ((char)c != 0) {
        int s74 = g_555d74;
        int s70 = g_555d70;
        int s6c = current_artifact_id;
        long sc4 = *(long *)&g_5788c4;
        g_555d74 = a;
        g_555d70 = b;
        current_artifact_id = fc;
        *(long *)&g_5788c4 = (long)this;
        game_script_vm->f4d09a0(c, LOM_SVP(d), 0);
        current_artifact_id = s6c;
        *(long *)&g_5788c4 = sc4;
        g_555d70 = s70;
        g_555d74 = s74;
    }
}
