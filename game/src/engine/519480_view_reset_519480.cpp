#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/views.h"
int E4Vw::f519480(int mode)
{
    if (lom_cld(8, &(f202ac)) == 0)
        return 0;
    if (mode == 0) {
        int h = f1f0 * 2 + 0x17f;
        int w = f1ec * 2 + 0x27f;
        int n;
        E4Rc r1, r2, r3;
        f1d8 = 0;
        r1.a = -f1fc;
        r1.b = -f200;
        r1.c = w - f1fc;
        r1.d = h - f200;
        n = f518b20(r1);
        f204 = n;
        n = f518540(n);
        f208 = n;
        f1e4 = 0;
        f1e8 = 0;
        r2.a = 0;
        r2.b = 0;
        r2.c = w;
        r2.d = h;
        r3.a = 0;
        r3.b = r1.b;
        r3.c = r1.c;
        r3.d = h;
        f518c50(r2, r3, 0);
        v2(0);
        f202c8 = 0;
        return 1;
    }
    f5192d0(ui_edge_scroll_dir);
    return 1;
}
