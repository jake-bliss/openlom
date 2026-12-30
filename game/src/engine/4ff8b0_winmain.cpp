#include "../../include/lom/unit.h"
static const int lom_cv0[] = {0,4,8,20,24,28,32,36,40};
static const int lom_cs0[] = {0,4,8,12,16,20,24,28,32};
#include "../../include/lom/game/files/file_windows.h"
#define E3IMP extern "C" __declspec(dllimport)
E3IMP void *__stdcall LoadIconA(void *, const char *);
E3IMP void *__stdcall LoadCursorA(void *, const char *);
E3IMP void *__stdcall GetStockObject(int);
E3IMP unsigned short __stdcall RegisterClassA(void *);
E3IMP int __stdcall GetSystemMetrics(int);
E3IMP void *__stdcall CreateWindowExA(unsigned, const char *, const char *, unsigned, int, int, int, int, void *, void *, void *, void *);
E3IMP void *__stdcall LoadAcceleratorsA(void *, const char *);
E3IMP int __stdcall DestroyWindow(void *);
E3IMP int __stdcall UpdateWindow(void *);
E3IMP void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
extern int __cdecl d1_477dd0(char **) __asm__("__Z19dp_conn_name_477dd0PPc");
extern int __cdecl d1_477c70(char *) __asm__("__Z20launch_dpstub_477c70Pc");
extern int __stdcall f5338f4(int);
extern int won_enabled_flag;
extern int app_quit_flag;
extern int f4ff890();
extern long __stdcall e3_4ff5e0(void *, unsigned, unsigned, long) __asm__("__Z11app_wndprocPvjjj");
struct E3Wc {
    unsigned style;
    void *proc;
    int cbCls, cbWnd;
    void *inst, *icon, *cursor, *brush;
    const char *menu, *name;
};
struct __attribute__((aligned(8))) E3Army {
    char pad[0x274];
#ifdef __LP64__
    char lom_gap_0[216]; unsigned accel;
#else
    void *accel;
#endif
    int f4ff050(int, void *, void *, char *) __asm__("__ZN4E3Wi8app_initEiiil");
    void f4ffa80() __asm__("__ZN4D5Ui14app_pump_frameEv");
};
#define E3ARMY ((E3Army *)&g_584ae8)
#ifdef __LP64__
extern "C" void lom_autosave_tick(void);
#endif
int __stdcall winmain(void *hInst, void *hPrev, char *cmd, int show)
{
    char *p = cmd;
    char cls[] = "SSCLASS";
    E3Wc wc;
    if (p[0] != '/' || p[1] != '*') {
        if (d1_477dd0(&p) == 0) {
            if (d1_477c70(p) != 0)
                return 1;
            won_enabled_flag = 1;
        }
    } else
        won_enabled_flag = 1;
    for (int i = 0; i < 10; i++)
        ((int *)&wc)[((lom_cm(lom_cv0, lom_cs0, 9, 0 + lom_ix(i) * 4) - 0) / 4)] = 0;
    wc.style = 8;
    wc.proc = (void *)e3_4ff5e0;
    wc.cbCls = 0;
    wc.cbWnd = 0;
    wc.inst = hInst;
    wc.icon = LoadIconA(hInst, (const char *)0x65);
    wc.cursor = LoadCursorA(0, (const char *)0x7f00);
    wc.brush = GetStockObject(4);
    wc.menu = 0;
    wc.name = cls;
    if (RegisterClassA(&wc) != 0) {
        int h = GetSystemMetrics(1);
        int w = GetSystemMetrics(0);
        void *wnd = CreateWindowExA(0, cls, "Lords of Magic", 0x90080000, 0, 0, w, h, 0, 0, hInst, 0);
        if (wnd != 0) {
            #ifdef __LP64__
            E3ARMY->accel = (unsigned)(unsigned long)LoadAcceleratorsA(hInst, "ACCEL_KEYS");
#else
            E3ARMY->accel = LoadAcceleratorsA(hInst, "ACCEL_KEYS");
#endif
            __try {
                if (E3ARMY->f4ff050(0, hInst, wnd, p) == 0) {
                    DestroyWindow(wnd);
                    return 0;
                } else {
                    UpdateWindow(wnd);
                    OutputDebugStringA("Before WinMain message loop\r\n");
                    while (app_quit_flag == 0) {
                        E3ARMY->f4ffa80();
#ifdef __LP64__
                        if (app_quit_flag == 0)
                            lom_autosave_tick();
#endif
                    }
                    f5338f4(1);
                }
            } __except (f4ff890()) {
                OutputDebugStringA("In exception handler\r\n");
            }
            OutputDebugStringA("Past exception handler\r\n");
        }
    }
    return 0;
}
