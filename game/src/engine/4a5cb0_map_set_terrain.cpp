#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/core/engine.h"
extern int map_dir8_dx[];
extern int neighbor8_dy[];
struct Ov4a5 { void f5179f0(int, int) __asm__("__ZN7E4GBase2v4Eii"); };
extern Ov4a5 g_5876d0;
#include "../../include/lom/types/tile_defs.h"
struct Cl4a5 { short v; short pad; int pad2; };
struct Mp4a5 : Map {
    int f4a5170(int, int) __asm__("__ZN3Map10cell_indexEii");
    int f4a5240(int, int) __asm__("__ZN3Map8get_tileEii");
    int f4a51c0(int, int) __asm__("__ZN3Map9loc_indexEii");
    void f4a9d10(int) __asm__("__ZN4Self18core_helper_4a9d10Ei");
    void f5047d0(int) __asm__("__ZN4G10N10nop_5047d0Ei");
    int map_set_terrain(int x, int y, int own);
};
int Mp4a5::map_set_terrain(int x, int y, int own)
{
    int loc[8];
    if ((*(Cl4a5 * *)&cells) == 0) return 0;
    int idx = f4a5170(x, y);
    int diff = tiledefs.lookup((*(Cl4a5 * *)&cells)[idx].v) != own;
    int hh = -1;
    for (int i = 0; i < 8; i++) {
        int val;
        int nx = map_dir8_dx[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622240 + lom_ix(i) * 4) - 5625092) / 4)] + x;
        if (wrap == 0 && (nx < 1 || nx >= cw - 1 || neighbor8_dy[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622272 + lom_ix(i) * 4) - 5625124) / 4)] + y < 1 || neighbor8_dy[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622272 + lom_ix(i) * 4) - 5625124) / 4)] + y >= ch - 1)) {
            if (hh < 0) hh = tiledefs.f509570(tiledefs.tileset_self_match(own));
            val = hh;
        } else {
            val = f4a5240(map_dir8_dx[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622240 + lom_ix(i) * 4) - 5625092) / 4)] + x, neighbor8_dy[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622272 + lom_ix(i) * 4) - 5625124) / 4)] + y);
        }
        loc[i] = val;
    }
    TileMatches *p = tiledefs.f509280(own, loc);
    if (p == 0 || p->cnt < 1) p = tiledefs.tileset_self_match(own);
    if (p != 0 && p->vals[(*(Cl4a5 * *)&cells)[idx].v] != 0) return 1;
    int q = tiledefs.f509570(p);
    if (q != (*(Cl4a5 * *)&cells)[idx].v) {
        (*(Cl4a5 * *)&cells)[idx].v = (short)q;
        g_5876d0.f5179f0(x, y);
        f4a9d10(idx);
        for (int j = -1; j <= 1; j++)
            for (int k = -1; k <= 1; k++)
                f5047d0(f4a51c0(x + j, y + k));
    }
    if (diff != 0) {
        for (int i = 0; i < 8; i++)
            map_set_terrain(map_dir8_dx[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622240 + lom_ix(i) * 4) - 5625092) / 4)] + x, neighbor8_dy[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622272 + lom_ix(i) * 4) - 5625124) / 4)] + y, tiledefs.lookup(f4a5240(map_dir8_dx[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622240 + lom_ix(i) * 4) - 5625092) / 4)] + x, neighbor8_dy[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622272 + lom_ix(i) * 4) - 5625124) / 4)] + y)));
    }
    return 1;
}
