#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Z7::sel_save_to_file(void *fp)
{
    char *p;
    int n;
    if (fp == 0)
        return 0;
    p = (char *)this + (145468);
    n = 8;
    do {
        eng_fwrite(p, 0x310, 1, fp);
        p += 0x400;
        n--;
    } while (n != 0);
    return 1;
}
