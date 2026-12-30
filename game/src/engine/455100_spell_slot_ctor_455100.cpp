#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128,136,144};
#include "../../include/lom/maps/offmap20.h"

struct __attribute__((aligned(8))) G2rSl {
    int a[10];
    int b[6];
    int c[6];
    int f2c; char lom_gap_3[4]; int  f30;
    char lom_gap_4[4]; char f34; char  f35; char  f36;
    char p37;
    char lom_gap_5[4]; int f38; char lom_gap_6[4]; int  f3c; char lom_gap_7[4]; int  f40; char lom_gap_8[4]; int  f44; char lom_gap_9[4]; int  f48;
    char lom_gap_10[4]; char f4c; char  f4d;
    char p4e[2];
    float f50; float  f54; float  f58;
    int f5c; int  f60;
    G2rSl();
};
G2rSl::G2rSl()
{
    f50 = 3.0f;
    f54 = 3.0f;
    lom_cst(8, &(f38),  (-1));
    lom_cst(8, &(f3c),  (-1));
    lom_cst(8, &(f40),  (-1));
    f4c = -1;
    f34 = -1;
    f35 = -1;
    f36 = -1;
    lom_cst(8, &(f44),  (-1));
    lom_cst(8, &(f2c),  (-1));
    lom_cst(8, &(f30),  (-1));
    lom_cst(8, &(f48),  (-1));
    f5c = 40;
    f60 = 60;
    f58 = 3.49f;
    f4d = 7;
    for (int i = 0; i < 5; i++) {
        lom_cst(lom_cnw(lom_cn0, 19, (char *)&(a[((lom_cm(lom_offmap20_v, lom_offmap20_s, 20, 0 + lom_ix(i) * 4) - 0) / 4)]) - (char *)(a) + 0), &(a[((lom_cm(lom_offmap20_v, lom_offmap20_s, 20, 0 + lom_ix(i) * 4) - 0) / 4)]),  (-1));
        if (i < 3) {
            lom_cst(lom_cnw(lom_cn0, 19, (char *)&(b[((lom_cm(lom_offmap20_v, lom_offmap20_s, 20, 20 + lom_ix(i) * 4) - 40) / 4)]) - (char *)(b) + 40), &(b[((lom_cm(lom_offmap20_v, lom_offmap20_s, 20, 20 + lom_ix(i) * 4) - 40) / 4)]),  (-1));
            lom_cst(lom_cnw(lom_cn0, 19, (char *)&(c[((lom_cm(lom_offmap20_v, lom_offmap20_s, 20, 32 + lom_ix(i) * 4) - 64) / 4)]) - (char *)(c) + 64), &(c[((lom_cm(lom_offmap20_v, lom_offmap20_s, 20, 32 + lom_ix(i) * 4) - 64) / 4)]),  (-1));
        }
    }
}
