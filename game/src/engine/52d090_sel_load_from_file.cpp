#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Z7::sel_load_from_file(void *fp)
{
    char *p;
    int n;
    if (fp == 0)
        return 0;
    p = (char *)this + (145468);
    n = 8;
    do {
        eng_fread(p, 0x310, 1, fp);
        p += 0x400;
        n--;
    } while (n != 0);
    *(int *)&g_5a8080 = g_5aa254;
    return 1;
}
