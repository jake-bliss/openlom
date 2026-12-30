#include "../../include/lom/unit.h"
static const int lom_cv0[] = {0,4,160,172,176,884};
static const int lom_cs0[] = {0,4,8,12,16,20};
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/direct.h"
extern char net_str_need_id[];
#define N(T, o) (*(T *)((char *)this + (o)))
G7Ni::G7Ni()
{
    N(int, 920) = 100;
    N(char, 220) = 0;
    N(int, 224) = 0;
    N(int, 228) = 0;
    N(int, 232) = 0;
    g_5cd368 = 0;
    f4b6900((char *)this + (276), 0x19);
    f4b6900((char *)this + (240), 0x1f);
    strcpy((char *)this + (276), (const char *)&net_str_need_id);
    for (int i = 0; i < 4; i++) {
        char *r = (char *)this + (16) + i * 0x25;
        memset(r, 0, 0x25);
        f4b6900(r + 8, 0x19);
        *(int *)r = 0xffff;
    }
    int j;
    for (j = 0; j < 8; j++)
        f4b6900((char *)this + (324) + (lom_cm(lom_cv0, lom_cs0, 6, 308 + lom_ix(j * 0x32)) - 324), 0x32);
    int k;
    for (k = 0; k < 5; k++)
        f4b6900((char *)this + (736) + (lom_cm(lom_cv0, lom_cs0, 6, 720 + lom_ix(k * 0x1f)) - 736), 0x1f);
    N(int, 304) = 1;
    N(int, 728) = 0;
    N(int, 892) = 0;
    N(int, 732) = 0;
    N(int, 272) = 0;
    N(int, 908) = 200;
    N(int, 912) = 5000;
    lom_cst(8, &((*(int *)((char *)this + (896)))),  (0));
#ifdef __LP64__
    g_5cd364 = 0;
#else
    g_5cd364 = (int)CreateEventA(0, 0, 0, 0);
#endif
    N(int, 8) = 0;
    N(int, 924) = 10;
    N(int, 916) = 10;
    N(int, 928) = 0;
}
