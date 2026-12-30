extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_CT.h"
extern int g_5cd2f0;
extern CT *g_5cd2f4;
struct SlotL {
    int d0[5];
    char lom_gap_0[12]; lom_iptr f14; lom_iptr  f18; lom_iptr  f1c;
    int f20; char lom_gap_1[4]; int  f24;
    char lom_gap_2[4]; int d28[8];
    char lom_gap_3[8]; int f48;
    SlotL() __asm__("__lom_thisret___ZN5G12St7f526e40Ev");
    ~SlotL() __asm__("__lom_thisret___ZN5G12St7f526e90Ev");
    int unit_slot_init(int a, int b) __asm__("__ZN5G12Sl14unit_slot_initEij");
    void f522350(int a, int b, int *out) __asm__("__lom_abi_b59eeafc86");
};
extern ArmyQ g_5ad66c;
extern int g_5ad688;
extern int g_5ad694;
extern int g_5ad6b4;
extern int g_5ad6b8;
extern int g_5ad6bc;
extern SlotL g_5ad730;
struct LfV {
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
struct LfK : LfV {
    int f4; char lom_gap_0[4]; int  f8; char lom_gap_1[4]; int  fc; char lom_gap_2[4]; int  f10; char lom_gap_3[4]; int  f14; char lom_gap_4[4]; int  f18; char lom_gap_5[4]; int  f1c;
    int unit_type_get_maintenance_cost(int idx, int b, int *out);
};
int LfK::unit_type_get_maintenance_cost(int idx, int b, int *out)
{
    for (int j = 0; j < 5; j++)
        out[j] = 0;
    CT *r;
    if (idx >= 0 && idx < g_5cd2f0 && g_5cd2f4)
        r = &g_5cd2f4[idx];
    else
        r = 0;
    int ret;
    if (!r)
        ret = 0;
    else {
        SlotL s;
        if (!s.unit_slot_init(idx, b))
            ret = 0;
        else {
            s.f24 = b;
            g_5ad66c.f411760();
            g_5ad694 = -12;
            g_5ad730 = s;
            g_5ad6b8 = 1;
            g_5ad6bc = 0;
            g_5ad6b4 = v15();
            g_5ad688 = lom_cld(8, &(f1c));
            g_5ad730.f522350(-12, 0, out);
            s.f18 = 0;
            s.f1c = 0;
            s.f14 = 0;
            g_5ad66c.f411760();
            for (int i = 0; i < 5; i++)
                out[i] = -out[i];
            ret = 1;
        }
    }
    return ret;
}
