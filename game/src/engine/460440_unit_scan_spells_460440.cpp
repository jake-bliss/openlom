#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/nfield.h"
#include "../../include/lom/types/sound_manager.h"
extern int g_5cd2f0;
extern char *g_5cd2f4;
extern SoundManager g_585408;
void __fastcall unit_scan_spells(EntityTable *t)
{
    for (int i = t->first_dynamic; i <= t->max_used; i++) {
        Entity *e = t->get(i);
        if (e && e->class_id == 0) {
            int k = (*(int *)((char *)(void *)((lom_iptr)(e) | 0) + (384)));
            char *u;
            if (k < 0 || k >= g_5cd2f0 || g_5cd2f4 == 0)
                u = 0;
            else
                u = g_5cd2f4 + ((lom_ix(k * 1000) - 0) / 1000 * 1104 + 0);
            if (u) {
                if (PF(u, int, 768) >= 0)
                    g_585408.sound_load_static(PF(u, int, 768));
                if (PF(u, int, 772) >= 0)
                    g_585408.sound_load_static(PF(u, int, 772));
                if (PF(u, int, 776) >= 0)
                    g_585408.sound_load_static(PF(u, int, 776));
            }
        }
    }
}
