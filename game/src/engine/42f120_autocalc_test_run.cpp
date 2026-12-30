#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128,136,144,152,160,168,176,200,208,216,224,232,240,248,256,264,272,280,288,296,304,312,320,328,336,344,352,360,368,384,416,424,432,440,448,456,464,504,536,544,552,560,568,576,584,624,656,664,672,680,688,696,704,744,776,784,792,800,808,816,824,864,896,904,912,920,928,936,944,984,1016,1024,1032,1040,1048,1056,1064,1104,1136,1144,1152,1160,1168,1176,1184,1224,1256,1264,1272,1280,1288,1296,1304,1344,1376,1384,1392,1400,1408,1416,1424,1464,1496,1504,1512,1520,1528,1536,1544,1584,1616,1624,1632,1640,1648,1656,1664,1704,1736,1744,1752,1760,1768,1776,1784,1824,1856,1864,1872,1880,1888,1896,1904,1944,1976,1984,1992,2000,2008,2016,2024,2064,2096,2104,2112,2120,2128,2136,2144,2184,2224,2232,2240,2248,2256,2264,2272,2280,2288,2296,2304,2312,2320,2336,2368,2416,2424,2432,2440,2448,2456,2464,2472,2480,2488,2496,2504,2512,2520,2528,2536,2544,2552,2560,2568,2576,2584,2592,2616,2624,2632,2640,2648,2656,2664,2672,2680,2688,2696,2704,2712,2720,2728,2736,2744,2752,2760,2768,2776,2784,2800,2832,2840,2848,2856,2864,2872,2880,2920,2952,2960,2968,2976,2984,2992,3000,3040,3072,3080,3088,3096,3104,3112,3120,3160,3192,3200,3208,3216,3224,3232,3240,3280,3312,3320,3328,3336,3344,3352,3360,3400,3432,3440,3448,3456,3464,3472,3480,3520,3552,3560,3568,3576,3584,3592,3600,3640,3672,3680,3688,3696,3704,3712,3720,3760,3792,3800,3808,3816,3824,3832,3840,3880,3912,3920,3928,3936,3944,3952,3960,4000,4032,4040,4048,4056,4064,4072,4080,4120,4152,4160,4168,4176,4184,4192,4200,4240,4272,4280,4288,4296,4304,4312,4320,4360,4392,4400,4408,4416,4424,4432,4440,4480,4512,4520,4528,4536,4544,4552,4560,4600,4640,4648,4656,4664,4672,4680,4688,4696,4704,4712,4720,4728,4736,4752,4784};
static const int lom_cn1[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128,136,144,152,160,168,176,200,208,216,224,232,240,248,256,264,272,280,288,296,304,312,320,328,336,344,352,360,368,384,416,424,432,440,448,456,464,504,536,544,552,560,568,576,584,624,656,664,672,680,688,696,704,744,776,784,792,800,808,816,824,864,896,904,912,920,928,936,944,984,1016,1024,1032,1040,1048,1056,1064,1104,1136,1144,1152,1160,1168,1176,1184,1224,1256,1264,1272,1280,1288,1296,1304,1344,1376,1384,1392,1400,1408,1416,1424,1464,1496,1504,1512,1520,1528,1536,1544,1584,1616,1624,1632,1640,1648,1656,1664,1704,1736,1744,1752,1760,1768,1776,1784,1824,1856,1864,1872,1880,1888,1896,1904,1944,1976,1984,1992,2000,2008,2016,2024,2064,2096,2104,2112,2120,2128,2136,2144,2184,2224,2232,2240,2248,2256,2264,2272,2280,2288,2296,2304,2312,2320,2336,2368};
#include "../../include/lom/maps/offmap460.h"

#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
struct G1DVm2 : GameScript {};
struct G1DB2 {
    void f419d00(void *) __asm__("__ZN6ArmyCp18army_copy_snapshotEPKS_");
};
struct G1DPair2 {
    int autocalc_test_run(G1DVm2 *vm, int *src, void *o);
};
#ifdef __LP64__
extern ScriptValue lom_autocalc_proc;
void lom_autocalc_logged(GameScript *vm);
#endif
int G1DPair2::autocalc_test_run(G1DVm2 *vm, int *src, void *o)
{
    int *me = (int *)this;
    int i;
#ifdef __LP64__
    if ((char)lom_autocalc_proc.tag == 0)
        return 0;
#else
    if (PF(this, char, 0xc30) == 0)
        return 0;
#endif
    for (i = 0; i < 0x11; i++)
        lom_cst(lom_cnw(lom_cn0, 362, (char *)&(me[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 0 + lom_ix(i) * 4) - 0) / 4)]) - (char *)(me) + 0), &(me[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 0 + lom_ix(i) * 4) - 0) / 4)]),  (lom_cld(lom_cnw(lom_cn1, 181, (char *)&(src[((lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 0 + lom_ix(i) * 4) - 0) / 4)]) - (char *)(src) + 0), &(src[((lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 0 + lom_ix(i) * 4) - 0) / 4)]))));
    lom_cst(8, &(me[(22)]),  (0));
    lom_cst(8, &(me[(34)]),  (lom_cld(8, &(src[(34)]))));
    lom_cst(8, &(me[(36)]),  (lom_cld(8, &(src[(36)]))));
    lom_cst(8, &(me[(38)]),  (lom_cld(8, &(src[(38)]))));
    lom_cst(8, &(me[(40)]),  (lom_cld(8, &(src[(40)]))));
    lom_cst(8, &(me[(42)]),  (lom_cld(8, &(src[(42)]))));
    lom_cst(8, &(me[(44)]),  (lom_cld(8, &(src[(44)]))));
    me[(46)] = src[(46)];
    me[(47)] = src[(47)];
    me[(48)] = src[(48)];
    for (i = 0x1a; i < 0x30; i++)
        lom_cst(lom_cnw(lom_cn0, 362, (char *)&(me[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 0 + lom_ix(i) * 4) - 0) / 4)]) - (char *)(me) + 0), &(me[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 0 + lom_ix(i) * 4) - 0) / 4)]),  (lom_cld(lom_cnw(lom_cn1, 181, (char *)&(src[((lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 0 + lom_ix(i) * 4) - 0) / 4)]) - (char *)(src) + 0), &(src[((lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 0 + lom_ix(i) * 4) - 0) / 4)]))));
    me[(94)] = src[(94)];
    for (int k = 0; k < 15; k++)
        for (i = 0; i < 0x13; i++)
            lom_cst(lom_cnw(lom_cn0, 362, (char *)&(me[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 0 + lom_ix(0x31 + k * 0x13 + i) * 4) - 0) / 4)]) - (char *)(me) + 0), &(me[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 0 + lom_ix(0x31 + k * 0x13 + i) * 4) - 0) / 4)]),  (lom_cld(lom_cnw(lom_cn1, 181, (char *)&(src[((lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 0 + lom_ix(0x31 + k * 0x13 + i) * 4) - 0) / 4)]) - (char *)(src) + 0), &(src[((lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 0 + lom_ix(0x31 + k * 0x13 + i) * 4) - 0) / 4)]))));
    for (i = 0x14e; i < 0x15a; i++)
        lom_cst(lom_cnw(lom_cn0, 362, (char *)&(me[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 0 + lom_ix(i) * 4) - 0) / 4)]) - (char *)(me) + 0), &(me[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 0 + lom_ix(i) * 4) - 0) / 4)]),  (lom_cld(lom_cnw(lom_cn1, 181, (char *)&(src[((lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 0 + lom_ix(i) * 4) - 0) / 4)]) - (char *)(src) + 0), &(src[((lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 0 + lom_ix(i) * 4) - 0) / 4)]))));
    for (i = 0x15a; i < 0x163; i++)
        lom_cst(lom_cnw(lom_cn0, 362, (char *)&(me[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 0 + lom_ix(i) * 4) - 0) / 4)]) - (char *)(me) + 0), &(me[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 0 + lom_ix(i) * 4) - 0) / 4)]),  (lom_cld(lom_cnw(lom_cn1, 181, (char *)&(src[((lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 0 + lom_ix(i) * 4) - 0) / 4)]) - (char *)(src) + 0), &(src[((lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 0 + lom_ix(i) * 4) - 0) / 4)]))));
    for (i = 0x163; i < 0x16b; i++)
        lom_cst(lom_cnw(lom_cn0, 362, (char *)&(me[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 0 + lom_ix(i) * 4) - 0) / 4)]) - (char *)(me) + 0), &(me[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 0 + lom_ix(i) * 4) - 0) / 4)]),  (lom_cld(lom_cnw(lom_cn1, 181, (char *)&(src[((lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 0 + lom_ix(i) * 4) - 0) / 4)]) - (char *)(src) + 0), &(src[((lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 0 + lom_ix(i) * 4) - 0) / 4)]))));
    PF(this, char, 2360) = PF(src, char, 2360);
    for (i = 0x16c; i < 0x172; i++)
        lom_cst(lom_cnw(lom_cn0, 362, (char *)&(me[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 0 + lom_ix(i) * 4) - 0) / 4)]) - (char *)(me) + 0), &(me[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 0 + lom_ix(i) * 4) - 0) / 4)]),  (lom_cld(lom_cnw(lom_cn1, 181, (char *)&(src[((lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 0 + lom_ix(i) * 4) - 0) / 4)]) - (char *)(src) + 0), &(src[((lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 0 + lom_ix(i) * 4) - 0) / 4)]))));
    PF(this, char, 2396) = PF(src, char, 2396);
    me[(600)] = src[(600)];
    PF(this, char, 2404) = PF(src, char, 2404);
    me[(602)] = src[(602)];
    PF(this, char, 2412) = PF(src, char, 2412);
    ((G1DB2 *)((char *)this + (2416)))->f419d00(o);
    lom_cst(8, &(me[(20)]),  (-13));
    lom_cst(8, &(me[(624)]),  (-14));
#ifdef __LP64__
    for (i = 0; i < 15; i++) {
        ((G1DArmyPair *)me)->u[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 3000 + lom_ix(i) * 4) - 4832) / 4)] = 0;
        ((G1DArmyPair *)me)->v[i] = 0;
    }
#else
    for (i = 0; i < 15; i++) {
        me[0x2ee + i] = 0;
        me[0x2fd + i] = 0;
    }
#endif
#ifdef __LP64__
    lom_autocalc_logged(vm);
#else
    vm->exec_checked(PF(this, int, 0xc30), LOM_SVI32(PF(this, int, 0xc34)), 0);
#endif
    return 1;
}
