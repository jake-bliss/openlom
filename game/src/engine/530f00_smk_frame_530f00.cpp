#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
#ifdef __LP64__
#define SurfArg void *
#define SmkArg char *
#else
#define SurfArg int
#define SmkArg int
#endif
struct D2Cn {
    virtual int __stdcall m0() = 0;
    virtual int __stdcall m1() = 0;
    virtual int __stdcall m2() = 0;
    virtual int __stdcall m3() = 0;
    virtual int __stdcall m4() = 0;
    virtual int __stdcall m5(int, SurfArg, int *, int, int *) = 0;
    virtual int __stdcall m6() = 0;
    virtual int __stdcall m7(int, int, SurfArg, int *, int) = 0;
};
extern "C" __declspec(dllimport) int __stdcall h54d360(SmkArg h);
extern "C" __declspec(dllimport) int __stdcall h54d358(SmkArg h);
extern D2Cn *win_primary_surface;
extern D2Cn *win_back_surface;
extern SurfArg g_585174;
extern SurfArg g_58517c;
struct D2Sh {
    SmkArg h;
    char p04[0x20c - 4];
    char lom_gap_0[8]; int f20c;
    char p210[0x21c - 0x210];
    int f21c;
    int f220;
    int f224;
    void f531930() __asm__("__ZN4D2Sq7smk_palEv");
    void f5319b0(int mode, int a, int b) __asm__("__ZN4D2Sq8smk_blitEiii");
    void smk_frame();
};
void D2Sh::smk_frame()
{
    int r[4];
    int dw[25];
    h54d360(h);
    r[1] = 0;
    r[3] = 0x1e0;
    r[0] = 0;
    r[2] = 0x280;
    if (f224 != 0) {
        f5319b0(1, f21c, f220);
    } else {
        f5319b0(4, f21c, f220);
        win_back_surface->m7(0, 0, g_585174, r, 0);
    }
    h54d358(h);
    if (*(int *)((LOM_UNSHIFTED("src/eng/530f00_smk_frame_530f00.cpp:53: +: object of unknown layout"), h + 0x68)) != 0)
        f531930();
    if (f224 != 0) {
        win_primary_surface->m7(f21c, f220, (SurfArg)win_back_surface, &f20c, 0);
        return;
    }
    dw[0] = 100;
    dw[23] = 0;
    dw[24] = 0;
    win_back_surface->m5(0, g_58517c, &f20c, 0x1010000, dw);
    win_primary_surface->m7(0, 0, (SurfArg)win_back_surface, 0, 0);
}
