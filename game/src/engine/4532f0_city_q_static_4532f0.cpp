#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
struct G2dTbl {
    int d[20];
};
extern G2dTbl g_579300;
struct __attribute__((aligned(8))) G2dQ {
    int a;
    char lom_gap_0[4]; int b;
    int f4d61b0(G2dTbl *) __asm__("__ZN9PairTable4initEPK9PairEntry");
    int f4d6220(lom_iptr, int, lom_iptr) __asm__("__ZN10FieldTable7pop_idxEP10GameScriptiPv");
    int f4d61e0(lom_iptr, int, lom_iptr) __asm__("__ZN10FieldTable8push_idxEP10GameScriptiPv");
    G2dQ()
    {
        lom_cst(8, &(a),  (0));
        b = 0;
        f4d61b0(&g_579300);
    }
};
G2dQ g_5792c8;
struct G2dW {
    int city_mod_data_pop_field(lom_iptr a, int b);
    int city_mod_data_push_field(lom_iptr a, int b);
};
int G2dW::city_mod_data_pop_field(lom_iptr a, int b)
{
    return g_5792c8.f4d6220(a, b, LOM_P2I(this));
}
int G2dW::city_mod_data_push_field(lom_iptr a, int b)
{
    return g_5792c8.f4d61e0(a, b, LOM_P2I(this));
}
