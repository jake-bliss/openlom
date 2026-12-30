#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/hud_time.h"
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
extern "C" __declspec(dllimport) void *__stdcall SetCapture(void *h);
extern "C" __declspec(dllimport) int __stdcall ReleaseCapture(void);
struct D3Hit47b920 {
    int f4a61e0(int x, int y) __asm__("__lom_abi_c657faba73");
};
struct D3Dr47b920 {
    void f47fe30(int a, int b, int c) __asm__("__lom_abi_069fe4eded");
    void f47fde0(int a, int b) __asm__("__lom_abi_9464f58d6f");
};
#ifdef __LP64__
#define N3HW unsigned
#define N3HP(x) ((void *)(unsigned long)(x))
#else
#define N3HW void *
#define N3HP(x) (x)
#endif
struct __attribute__((aligned(8))) D3Ui47b920 {
    char p0[0x26c];
    char lom_gap_0[212]; N3HW hwnd;
    char lom_gap_1[4]; char p270[0x232a4 - 0x270];
    char lom_gap_2[1212]; int idx;
    char p232a8[0x232ac - 0x232a8];
    char rec[1];
    int f500bf0(int x, int y) __asm__("__ZN5E3Cur21ui_update_edge_scrollEii");
    int mouse_capture_47b920(int msg, int x, int y);
};
extern int g_5832fc;
#define D3R(i) (*(int *)((char *)this + (i) * 0x400 + 0x232ac))
int D3Ui47b920::mouse_capture_47b920(int msg, int x, int y)
{
    switch (msg) {
    case 0x201: {
        g_5832fc = ((D3Hit47b920 *)((char *)lom_gv_5ae958))->f4a61e0(x, y);
        SetCapture(N3HP(lom_cld ( 8 , & ( hwnd))) ) ;
        int o = idx * 0x400;
        if (*(int *)((char *)this + o + (145476)) != 0) {
            float *f = (float *)((char *)this + o + (145480));
            *f = (float)fabs(*f);
            o = idx * 0x400;
            ((D3Dr47b920 *)((char *)lom_gv_5aa12c))->f47fe30(g_5832fc, *(int *)((char *)this + o + (145472)), *(int *)((char *)this + o + (145480)));
            return 0;
        }
        ((D3Dr47b920 *)((char *)lom_gv_5aa12c))->f47fde0(g_5832fc, *(int *)((char *)this + o + (145472)));
        return 0;
    }
    case 0x204: {
        g_5832fc = ((D3Hit47b920 *)((char *)lom_gv_5ae958))->f4a61e0(x, y);
        SetCapture(N3HP(lom_cld ( 8 , & ( hwnd))) ) ;
        int i = idx;
        if (*(int *)((char *)this + i * 0x400 + (145476)) != 0) {
            float *f = (float *)((char *)this + i * 0x400 + (145480));
            *f = -(float)fabs(*f);
            int o = idx * 0x400;
            ((D3Dr47b920 *)((char *)lom_gv_5aa12c))->f47fe30(g_5832fc, *(int *)((char *)this + o + (145472)), *(int *)((char *)this + o + (145480)));
            return 0;
        }
        ((D3Dr47b920 *)((char *)lom_gv_5aa12c))->f47fde0(g_5832fc, *(int *)((char *)this + i * 0x400 + (145472)));
        return 0;
    }
    case 0x200:
        if (*(int *)((char *)this + (153660)) != 0 || *(int *)((char *)this + (153688)) != 0) {
            int h = ((D3Hit47b920 *)((char *)lom_gv_5ae958))->f4a61e0(x, y);
            if (g_5832fc != h) {
                int i = idx;
                g_5832fc = h;
                if (*(int *)((char *)this + i * 0x400 + (145476)) != 0) {
                    ((D3Dr47b920 *)((char *)lom_gv_5aa12c))->f47fe30(h, (*(int *)((char *)this + (i) * 0x400 + (145472))), *(int *)((char *)this + i * 0x400 + (145480)));
                    f500bf0(x, y);
                    return 0;
                }
                ((D3Dr47b920 *)((char *)lom_gv_5aa12c))->f47fde0(h, (*(int *)((char *)this + (i) * 0x400 + (145472))));
            }
        }
        f500bf0(x, y);
        return 0;
    case 0x202:
    case 0x205:
        ReleaseCapture();
        g_5832fc = -1;
    default:
        return 0;
    }
}
