#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/unitrow.h"
#include "../../include/lom/types/c_CT.h"
struct __attribute__((aligned(8))) PL {
    char d[0x1d84];
char lom_gap_0[828]; };
extern PL player_table[];
extern int g_5cd2f0;
extern CT *g_5cd2f4;
int __cdecl fn5225b0(int, int, void *, int *) __asm__("__Z19unit_get_build_costiiP5EntIdP4Out5");
struct V {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual int v15();
};
struct Self : V {
    int building_get_hire_cost_info(int j, int k, int *out);
};
int Self::building_get_hire_cost_info(int j, int k, int *out)
{
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[3] = 0;
    out[4] = 0;
    int p = v15();
    PL *pl;
    CT *ct;
    if (p >= 0 && p < 16)
        pl = &player_table[p];
    else
        pl = 0;
    if (j >= 0 && j < g_5cd2f0 && g_5cd2f4)
        ct = &g_5cd2f4[j];
    else
        ct = 0;
    if (pl && ct && fn5225b0(j, k, this, out)) {
        int a = LOM_UT(ct, int, 0x84 + PF(this, int, 176) * 4);
        if (a <= PF(this, int, 184) && a >= 1)
            return LOM_UT(ct, int, 0x1c) == PF(this, short, 170);
    }
    return 0;
}
