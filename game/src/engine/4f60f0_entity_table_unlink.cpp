#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char str_unlink_invalid_sprite_id[];
extern void(__stdcall *g_54d0f8)(char *);
#include "../../include/lom/direct.h"
struct T4f60f0 : EntityTable {
    void entity_table_unlink(int i);
};
void T4f60f0::entity_table_unlink(int i)
{
    if (i >= 0 && i < cap) {
        Entity **p = &slots[i];
        if (*p != 0) {
            *p = 0;
            if (slots[max_used] == 0) {
                while (max_used > 0) {
                    max_used--;
                    if (slots[max_used] != 0)
                        break;
                }
            }
            if (!build_sorted_a())
                build_sorted_b();
        }
        return;
    }
    g_54d0f8(str_unlink_invalid_sprite_id);
}
