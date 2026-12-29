#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
extern "C" char *__cdecl strcpy(char *, const char *);
#pragma intrinsic(strcpy)
struct G5GsH : GameState { int file_read_hdr_483a10(void *fp, char *a, char *b); };
int G5GsH::file_read_hdr_483a10(void *fp, char *a, char *b)
{
    char *dst = a;
    memset(dst, 0, 0xa4);
    if (eng_fread(&a, 4, 1, fp) != 1)
        return 0;
#ifdef __LP64__
    if ((unsigned)(unsigned long)a > 0xa4)
        return 0;
#endif
    if (eng_fread(dst, (unsigned)a, 1, fp) != 1)
        return 0;
    if (*(int *)this < 99) {
        memset(b, 0, 0x240);
        char *d = b + 4;
        char *s = (char *)this + (32384);
        int i = 16;
        do {
            char *n = s;
            if (*s == 0)
                n = "???";
            strcpy(d, n);
            i--;
            *(int *)(d - 4) = *(int *)(s + (5760));
            d += 0x24;
            s += LOM_PLSTRIDE;
        } while (i != 0);
    } else if (eng_fread(b, 0x240, 1, fp) != 1)
        return 0;
    return 1;
}
