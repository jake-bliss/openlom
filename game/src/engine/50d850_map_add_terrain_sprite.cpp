#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_script.h"
#include "../../include/lom/direct.h"
struct __attribute__((aligned(8))) GS50 {
    char p[0x482c];
    char lom_gap_0[11140]; Map6 map;
    char p_[0x4848 - 0x482c - 1];
    char lom_gap_1[12]; EntityTable note;
    int map_add_terrain_sprite(int x, int y, int a);
};
int GS50::map_add_terrain_sprite(int x, int y, int a)
{
    int loc = map.loc_index(x, y);
    if (map.loc_find_id_of_class(loc, 1) == -1) {
        Cls50 *c = new Cls50(a);
        if (map.insert_entity(c, loc) == -1) {
            lom_delete(c);
            OutputDebugStringA("AddTree failed\r\n");
            return 0;
        }
        c->m50d770();
        c->vslot11();
        note.build_sorted_b();
    }
    return 1;
}
