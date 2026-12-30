#include "../../include/lom/unit.h"
#ifdef __LP64__
#define SurfArg void *
#else
#define SurfArg int
#endif
struct G11Com {
    virtual int __stdcall m0() = 0;
    virtual int __stdcall m1() = 0;
    virtual int __stdcall m2() = 0;
    virtual int __stdcall m3() = 0;
    virtual int __stdcall m4() = 0;
    virtual int __stdcall m5() = 0;
    virtual int __stdcall m6() = 0;
    virtual int __stdcall m7(int, int, SurfArg, int *, int) = 0;
};
extern G11Com *win_back_surface;
extern SurfArg g_585174;
int __stdcall com_5192b0(int a, int b, int c, int d)
{
#ifdef __LP64__
    int r[4] = {a, b, c, d};
    return win_back_surface->m7(0, 0, g_585174, r, 0);
#else
    return win_back_surface->m7(0, 0, g_585174, &a, 0);
#endif
}
