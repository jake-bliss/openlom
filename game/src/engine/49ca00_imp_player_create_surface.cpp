#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
#define G6BM(hd) (((G6ImpEnt *)(hd))->bm)
#else
#define G6BM(hd) ((hd)->bm)
#endif
void G6Sw::imp_player_create_surface()
{
    G6Dsc d;
    G6Ho *o = sk.src;
    if (o != 0) {
        G6Hd *hd = o->h;
        if (hd != 0) {
            G6Bm *bm = G6BM(hd);
            if (bm != 0) {
                imp_player_release_surface();
                if (bm->fl & 0x33) {
                    int w = bm->w;
                    int h = bm->h;
                    d.w = w;
                    G6Dd *dd = dd_object;
                    d.h = h;
                    d.sz = 0x6c;
                    d.fl = 0x1007;
                    d.caps = 0x840;
                    d.pfsz = 0x20;
                    d.pfbits = 8;
                    d.pffl = 0x60;
                    dd->CreateSurface(&d, &sk.surf, 0);
                    sk.surf->GetSurfaceDesc(&d);
                    g_58372c += d.pitch * d.h;
                }
            }
        }
    }
    sk.a8 = 0;
}
