#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
extern "C" void *__stdcall f533864(int, const char *, int, int);
void __stdcall f539ff0(void *, int, int, void *, void *);
extern "C" void f474e40(void) __asm__("__ZN5G4CB97f474e40Ev");
extern "C" void tracked_surface_dtor(void) __asm__("__ZN12J1Surf4717a020tracked_surface_dtorEv");
template <int N, int Z> struct J1Mc {
    char p[N];
    J1Mc()
    {
        surface_memory_bytes += 0x20;
        ((Surf *)this)->surface_clear_fields();
        if (Z) {
#ifdef __LP64__
            *(int *)(p + 0x40) = 0;
            *(int *)(p + 0x44) = 0;
#else
            *(int *)(p + 0x20) = 0;
            *(int *)(p + 0x24) = 0;
#endif
        }
    }
    ~J1Mc()
    {
        surface_memory_bytes -= 0x20;
        ((Surf *)this)->surface_free();
    }
};
struct J1Bc : J1BaseDt {
    J1Bc() { f10 = 0; f0 = 0; f4 = 0; f8 = 0; fc = 0; }
};
struct J1Ct471590 {
    char p0[0xc];
    J1Bc b0c;
    char p20[0x30];
    char lom_gap_0[24]; J1Mc<0x20, 0> m50;
    char lom_gap_1[32]; J1Mc<0x84, 1> m70;
    char lom_gap_2[36]; J1Mc<0x38, 1> mf4;
    char lom_gap_3[32]; J1Mc<0x44, 1> m12c;
    char lom_gap_4[36]; J1VDel *f170;
    char p174[0x28];
    char arr[0x160];
    J1Ct471590();
};
J1Ct471590::J1Ct471590()
{
    f539ff0(arr, LOM_SZ(0x38, 0x58), 4, (void *)f474e40, (void *)tracked_surface_dtor);
    lom_cst(8, &(*(int *)this),  (0));
    lom_cst(8, &(*(int *)((char *)this + (536))),  (0));
    *(int *)((char *)this + (544)) = -1;
    *(int *)((char *)this + (564)) = 0;
    *(int *)((char *)this + (548)) = 0;
    *(int *)((char *)this + (552)) = 0xffff;
    *(int *)((char *)this + (336)) = -1000;
    *(int *)((char *)this + (340)) = 0;
    *(int *)((char *)this + (8)) = 0x10;
    *(int *)((char *)this + (12)) = 0x10;
    if (b0c.f10)
        f53385e(b0c.f10, str_storm_h_path_lomse, 0x3f6, 0);
    b0c.f10 = 0;
    b0c.f0 = 0;
    b0c.f4 = 0;
    b0c.f8 = 0;
    b0c.fc = 0;
    int *q = (int *)((char *)this + (40));
    q[0] = 0;
    q[1] = 0;
    q[2] = 0x27f;
    q[3] = 0x1df;
    b0c.f10 = f533864(LOM_SZ(0x180, 0x300), str_storm_h_path_lomse, 0x3fa, 0);
    if (b0c.f10)
        b0c.f4 = 0x18;
    int *r = (int *)((char *)this + (56));
    r[0] = -1;
    r[1] = -1;
    r[2] = 0;
    lom_cst(8, &(r[(4)]),  (0));
    int *w = (int *)((char *)this + (280));
    lom_cst(8, &(w[0]),  (0)); w[(3)] = 0; w[(5)] = 0; w[(2)] = 0; w[(4)] = 0;
    lom_cst(8, &(*(int *)((char *)this + (80))),  (0));
    lom_cst(8, &(*(int *)((char *)this + (96))),  (0));
    w = (int *)((char *)this + (308));
    w[0] = 0xff; w[1] = 0xff; w[2] = 0xff; w[3] = 0; w[4] = 0; w[5] = 0; w[-1] = 0;
    *(int *)((char *)this + (272)) = 1000;
    *(int *)((char *)this + (276)) = 5000;
}
#ifdef __LP64__
extern "C" void lom_ui_release_4717b0(void *obj)
{
    J1Ct471590 *t = (J1Ct471590 *)obj;
    if (t->f170)
        lom_delete(t->f170);
    for (int i = 3; i >= 0; i--) {
        surface_memory_bytes -= 0x20;
        ((Surf *)(t->arr + i * LOM_SZ(0x38, 0x58)))->surface_free();
    }
    lom_destroy(&(t->m12c));
    lom_destroy(&(t->mf4));
    lom_destroy(&(t->m70));
    lom_destroy(&(t->m50));
    lom_destroy(&(t->b0c));
}
#endif
