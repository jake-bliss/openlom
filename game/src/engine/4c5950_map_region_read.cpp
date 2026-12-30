#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Ob::map_region_read(void *fp)
{
    unsigned char n;
    if (*(int *)&g_5aa12c < 0x39) {
        int old;
        f5397f0(&old, 4, 1, fp);
        c8 = (unsigned char)old;
        c9 = (unsigned char)old;
    } else {
        f5397f0(&c8, 1, 1, fp);
        f5397f0(&c9, 1, 1, fp);
    }
    f5397f0(&n, 1, 1, fp);
    if (n != 0) {
        if (s != 0)
            eng_dbg_free(s, eng_dbg_file, 0x3f6, 0);
        s = (char *)eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0);
        f5397f0(s, n, 1, fp);
    }
    f5397f0(&i10, 4, 1, fp);
    f5397f0(a0, 0x40, 1, fp);
    f5397f0(a1, 0x40, 1, fp);
    f5397f0(a2, 0x40, 1, fp);
    f5397f0(a3, 0x40, 1, fp);
    f5397f0(a4, 0x40, 1, fp);
    f5397f0(a5, 0x40, 1, fp);
    return 1;
}
