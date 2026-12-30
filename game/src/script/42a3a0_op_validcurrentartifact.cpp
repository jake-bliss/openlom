#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2b.h"
#include "../../include/lom/uslot.h"
void __cdecl op_validcurrentartifact(GameScript *vm)
{
    char *u = (char *)g_registry.lookup_unit(g_555d74, 0x2f);
    if (u != 0 && g_555d70 >= 0 && g_555d70 < LOM_UCOUNT(u)) {
        char *w = ((B428840 *)(USLOT(u, g_555d70)))->art_list_find_by_key(current_artifact_id);
        if (w != 0) {
            VM_PUSH_LOCALVAL(vm, 1, -1);
            return;
        }
    }
    VM_PUSH_LOCALVAL(vm, 1, 0);
}
