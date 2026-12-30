#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
struct G6DDSD { int dwSize, fl, h, w, pitch, p14[4]; lom_iptr surf; int p28[17]; };
struct G6DDPF { int dwSize, dwFlags, rest[6]; };
int G6Pl::surface_lock(G6Dds *surf, lom_iptr tag)
{
    G6DDSD d;
    G6DDPF pf;
    d.dwSize = 0x6c;
    if (a0 != 0)
        surface_free();
    int hr = surf->Lock(0, &d, 1, 0);
    if (hr == (int)0x887601c2) {
        ((G6Rm *)&g_584ae8)->display_restore_primary();
        hr = surf->Lock(0, &d, 1, 0);
    }
    if (hr != 0) {
        ddraw_check_result(hr, "surf->Lock(NULL,&ddsd,DDLOCK_SURFACEMEMORYPTR|DDLOCK_WAIT ,NULL)");
        return 0;
    }
    lom_cst(8, &(w),  (d.w));
    z18 = surf;
    lom_cst(8, &(h),  (d.h));
    lom_cst(8, &(pitch),  (d.pitch));
    a0 = d.surf;
    lom_cst(8, &(flags),  (0xa));
    pf.dwSize = 0x20;
    if (ddraw_check_result(surf->GetPixelFormat(&pf), "surf->GetPixelFormat(&pf)") != 0 && !(pf.dwFlags & 0x20))
        lom_cst(8, &(flags),  (0xc));
    LOM_X10SET(*this, tag);
    return 1;
}
