#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
int G6Tab::hotkey_table_run_key(int key)
{
    int buf[7];
    if (v == 0 || fl == 0)
        return 0;
    for (int i = 0; i < n; i++) {
        if (v[i].k == key) {
            g_54d284(buf, 0, 0x100, 0x108, 1);
            game_script_vm->f4d05e0(v[i].a, LOM_SVSTORED(v[i].b));
            return 1;
        }
    }
    return 0;
}
