#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/pooled_records.h"
extern char g_579278[];
int G2dRec::f44b660(void *fpa)
{
    void *fp = fpa;
    double d;
    f5397f0(&f8, 4, 1, fp);
    if (save_version < 0x47)
        f5397f0(&fpa, 4, 1, fp);
    f5397f0(&kind, 4, 1, fp);
    if (g_5aa12c < 0x65)
        f5397f0(g_579278, 0x1f, 1, fp);
    if (g_5aa12c < 0x3e)
        f5397f0(&d, 8, 1, fp);
    if (g_5aa12c >= 0x41) {
        if (save_version < 0x48)
            f5397f0(&fpa, 4, 1, fp);
        f5397f0(&f10, 4, 1, fp);
    }
    return 1;
}
