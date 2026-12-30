#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
#ifdef __LP64__
#define SurfArg void *
#define SmkArg char *
#else
#define SurfArg int
#define SmkArg int
#endif
struct D2Cm {
    virtual int __stdcall m0() = 0;
    virtual int __stdcall m1() = 0;
    virtual int __stdcall m2() = 0;
    virtual int __stdcall m3() = 0;
    virtual int __stdcall m4() = 0;
    virtual int __stdcall m5() = 0;
    virtual int __stdcall m6() = 0;
    virtual int __stdcall m7(int, int, SurfArg, int *, int) = 0;
};
extern "C" __declspec(dllimport) int __stdcall h54d364(SmkArg h);
extern void __cdecl f53bce0(void *p);
extern D2Cm *win_primary_surface;
extern SurfArg win_back_surface;
extern D2Cm *g_58517c;
struct D2Sk {
    SmkArg h;
    int f4;
    void *buf;
    char p0c[0x224 - 0xc];
    int f224;
    char lom_gap_0[4]; unsigned f228;
    int *f22c;
    int f230;
    void smk_close();
};
void D2Sk::smk_close()
{
    if (f4 != 0) {
        int v;
        h54d364(h);
        h = 0;
        f53bce0(buf);
        v = f230;
        buf = 0;
        f4 = 0;
        f224 = 1;
        if (v > -1) {
            D2Vm *vm = game_script_vm;
            D2Sv pv;
            pv.tag = 1;
            pv.i = v;
            if (vm->sp != 0) {
                D2Sv *st = vm->stack;
                int n = vm->sp - 1;
                vm->sp = n;
                st[n] = pv;
            } else {
                vm->err = 3;
                vm->f4d4550();
                vm->err = 0;
                vm->aux = 0;
            }
            game_script_vm->f4d05e0(f228, f22c);
        }
        if (f224 == 0) {
            ((ResMgr *)&g_584ae8)->view_clear_render_buffer();
            ((ResMgr *)&g_584ae8)->view_clear_back_buffer();
            win_primary_surface->m7(0, 0, win_back_surface, 0, 0);
            if (g_58517c != 0) {
                g_58517c->m2();
                g_58517c = 0;
            }
        }
    }
}
