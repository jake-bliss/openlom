#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/sound_manager.h"
struct O4b {
    void f4ba870() __asm__("__ZN4G8Ev7f4ba870Ev");
};
struct TabQ : EntityTable {
    void f4f60f0(int id) __asm__("__ZN7T4f60f019entity_table_unlinkEi");
};
struct ArmyU : Entity {
    void f4176d0(int v) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
    void army_tu_422d90();
};
extern SoundManager g_585408;
extern int g_5867a0;
void ArmyU::army_tu_422d90()
{
    f4176d0(0);
    g_5867a0 = lom_cld(8, &(id));
    g_585408.sound_stop_owner_channels();
    g_state.map.unlink(this, location);
    g_state.map.table.drop_transients(id);
    ((TabQ &)g_state.map.table).f4f60f0(id);
    ((O4b &)g_sort_flag).f4ba870();
}
