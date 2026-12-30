#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g6sn.h"
struct L5a {
    char *graphic_get_imp(int) __asm__("__ZN8G6ImpArr15graphic_get_impEi");
};
extern L5a imp_table;
struct __attribute__((aligned(8))) B43 {
    void building_info_free_image();
char lom_gap_0[8]; };
void B43::building_info_free_image()
{
    G6Sn *p = (G6Sn *)imp_table.graphic_get_imp(EF(int, 124));
    if (p) {
        p->imp_free();
        EF(int, 128) = -1;
        ((ResMgr *)&g_584ae8)->state_reset_4f6670(p);
    }
}
