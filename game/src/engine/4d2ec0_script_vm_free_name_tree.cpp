#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
void G9Sx::script_vm_free_name_tree(G9Nm *n)
{
    if (n != 0) {
        script_vm_free_name_tree(n->l);
        script_vm_free_name_tree(n->r);
        mem -= LOM_SZ(0x18, 0x30);
        if (n->name != 0)
            mem -= strlen(n->name);
        if (n->name != 0)
            eng_dbg_free(n->name, eng_dbg_file, 0x3f6, 0);
        eng_dbg_free(n, eng_dbg_file, 0x3eb, 0);
    }
}
