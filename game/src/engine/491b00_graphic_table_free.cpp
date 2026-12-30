#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void G6ImpArr::graphic_table_free()
{
    if (p != 0) {
        int i = 0;
        if (0 < cnt) {
            do {
                p[i].graphic_slot_release();
                i++;
            } while (i < cnt);
        }
        delete[] p;
        p = 0;
    }
}
