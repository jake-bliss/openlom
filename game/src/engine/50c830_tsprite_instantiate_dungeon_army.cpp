#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/terrain_sprite.h"
#include "../../include/lom/lp64.h"
extern GameScript *g_vm;
extern ScriptValue dungeon_army_instantiate_proc;
struct Self : TerrainSprite {
    void tsprite_instantiate_dungeon_army();
};
void Self::tsprite_instantiate_dungeon_army()
{
    GameScript *pvm = g_vm;
    VM_PUSH_LOCALVAL(pvm, 1, id);
    g_vm->exec_checked(dungeon_army_instantiate_proc.tag, LOM_SVSTORED(dungeon_army_instantiate_proc.u), -1);
    if (this->f5c < 0) {
        Entity *e = g_state.lookup_army(id, 0x2f);
        if (e)
            this->f5c = LOM_LINKIDX(e->get_link());
    }
}
