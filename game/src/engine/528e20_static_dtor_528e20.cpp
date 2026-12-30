#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
void __cdecl g12_528e20()
{
    if (!g_5d2f0c.a) {
        g_5d2f0c.a = 1;
        while (g_5d2f50.head != 0) {
            G12Nd *p = g_5d2f50.head;
            G12Nd *nx = p->next;
            g_5d2f50.head = nx;
            if (p != 0) {
                ((G12Ob *)p)->unit_effect_dtor();
                eng_dbg_free(p, eng_dbg_file, 0x3eb, 0);
            }
        }
    }
}
