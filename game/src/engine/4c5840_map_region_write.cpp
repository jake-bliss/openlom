#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Ob::map_region_write(void *fp)
{
    unsigned char n;
    f539660(&c8, 1, 1, fp);
    f539660(&c9, 1, 1, fp);
    if (s == 0)
        n = 0;
    else
        n = (unsigned char)(strlen(s) + 1);
    f539660(&n, 1, 1, fp);
    if (n != 0)
        f539660(s, n, 1, fp);
    f539660(&i10, 4, 1, fp);
    f539660(a0, 0x40, 1, fp);
    f539660(a1, 0x40, 1, fp);
    f539660(a2, 0x40, 1, fp);
    f539660(a3, 0x40, 1, fp);
    f539660(a4, 0x40, 1, fp);
    f539660(a5, 0x40, 1, fp);
    return 1;
}
