#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char g_5aa12c[];
extern char g_5ae958[];
struct Cb {
    lom_iptr f482ac0(int, int) __asm__("__ZN9GameState4findEii");
    int f4a51c0(int, int) __asm__("__ZN3Map9loc_indexEii");
    int f4a6f60(int, int) __asm__("__ZN7M4a6f6020map_nearest_free_locEii");
};
extern int g_5ae9c4;
extern int satellite_child_offsets[];
extern int g_5564e8;
extern int g_5564ec;
extern int g_5564f0;
extern int g_5564f4;
extern int g_556508;
extern int g_55650c;
struct BldgH {
    void bldg_site_pos(int *out, int kind);
};
void BldgH::bldg_site_pos(int *out, int kind)
{
    int *me = (int *)this;
    lom_uptr fl = ((Cb *)&g_5aa12c)->f482ac0(me[(20)], 3);
    fl = (fl != 0);
    int x = me[(14)] % g_5ae9c4;
    int y = me[(14)] / g_5ae9c4;
    switch (kind) {
    case 9:
        x = satellite_child_offsets[fl * 6] + x;
        y = satellite_child_offsets[fl * 6 + 1] + y;
        break;
    case 10:
        x = satellite_child_offsets[fl * 6 + 2] + x;
        y = satellite_child_offsets[fl * 6 + 3] + y;
        break;
    default:
        break;
    case 0xc:
        x = satellite_child_offsets[fl * 6 + 4] + x;
        y = satellite_child_offsets[fl * 6 + 5] + y;
        break;
    case 0xe:
        x = g_5564e8 + x;
        y = g_5564ec + y;
        break;
    case 0xf:
        x = g_5564f0 + x;
        y = g_5564f4 + y;
        break;
    case 0x10:
        x = g_556508 + x;
        y = g_55650c + y;
    }
    int r = ((Cb *)&g_5ae958)->f4a51c0(x, y);
    r = ((Cb *)&g_5ae958)->f4a6f60(r, 0x40000);
    int ry = r / g_5ae9c4;
    out[0] = r % g_5ae9c4;
    out[1] = ry;
}
