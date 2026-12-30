#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
extern char net_multisave_dir_name[];
extern char player_table[];
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char *, void *);
#include "../../include/lom/direct.h"
extern "C" char *__cdecl strcpy(char *, const char *);
#pragma intrinsic(strcpy)
G7Sv *__fastcall g7_4b4460(G7Sv *s)
{
    int i;
    volatile int pad[2];
    for (i = 0; i < 16; i++)
        s->a[i] = -1;
    int *bp = s->b;
    for (i = 0; i < 16; i++)
        s->b[i] = 0;
    s->f4bb4 = 0;
    int off = 0;
    s->f4bb8 = 0;
    char *cur = (char *)&player_table;
    s->f4bbc = 0;
    s->f4bc0 = 0;
    s->f4bc4 = 0;
    s->c9 = s->c8 = (char)0xff;
    lom_cst(8, &(s->f4b2c),  (0));
    do {
        bp[-16] = -1;
        *bp = 0;
        char *p = cur;
        if (off < 0 || 0x1d83f < off)
            p = 0;
        strcpy(p + (128), g_579274);
        off += 0x1d84;
        bp++;
        cur += LOM_PLSTRIDE;
    } while (off <= 0x1d83f);
    CreateDirectoryA((const char *)&net_multisave_dir_name, 0);
    pad[1] = 0;
    lom_cst(8, &(s->f8),  (0));
    s->f4c10 = 0;
    s->f4b30 = 0;
    return s;
}
