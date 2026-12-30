#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
#include "../../include/lom/direct.h"
extern char str_received_wm_close[];
extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(int);
extern "C" __declspec(dllimport) int __stdcall ValidateRect(void *, void *);
extern "C" __declspec(dllimport) void *__stdcall GetForegroundWindow(void);
extern "C" __declspec(dllimport) int __stdcall DefWindowProcA(void *, unsigned, unsigned, unsigned);
struct __attribute__((aligned(8))) D5Wn {
    char p000[0x26c];
    char lom_gap_0[212]; unsigned f26c;
    char lom_gap_1[4]; int f270;
    char p274[0x2be4 - 0x274];
    char lom_gap_2[544]; int f2be4;
    void f504ce0(int a, int b) __asm__("__ZN4E4Sc12view_refreshEii");
    void f4fe370() __asm__("__ZN6D5Game12app_shutdownEv");
    void display_present_back_buffer() __asm__("__ZN6G4CGfx27display_present_back_bufferEv");
    int f504740(unsigned w) __asm__("__ZN5G10Pv11post_504740Et");
    void f5043f0(unsigned k, int a, int b) __asm__("__ZN4E4Km16app_key_dispatchEiii");
    void f503790(unsigned m, unsigned x, unsigned y) __asm__("__ZN4D5Th17ui_mouse_dispatchEiii");
};
struct D5Nt {
    void f4b7870() __asm__("__ZN3G8N7f4b7870Ev");
    void f4b7940(unsigned p) __asm__("__ZN3G8N7f4b7940Ei");
};
#define D5W ((D5Wn *)&g_584ae8)
#define D5N ((D5Nt *)network_session)
extern int g_5a7adc;
int __stdcall app_wndproc(void *hwnd, unsigned msg, unsigned wp, unsigned lp)
{
    switch (msg) {
    case 5:
        switch (wp) {
        case 0:
            if (D5W->f2be4 == 1) {
                D5W->f504ce0(0, 0);
                D5W->f2be4 = 0;
            }
            break;
        case 1:
            D5W->f2be4 = 1;
            break;
        }
        return 0;
    case 2:
        app_quit_flag = 1;
        D5W->f4fe370();
        PostQuitMessage(0);
        return 0;
    case 0xf:
        if (D5W->f270 == 0) {
            ValidateRect(hwnd, 0);
            D5W->display_present_back_buffer();
        }
        return 0;
    case 7:
        if (wp != D5W->f26c) {
            g_5a7adc = 1;
            D5W->f504ce0(1, 0);
        }
        return 0;
    case 8:
        if (wp != D5W->f26c)
            g_5a7adc = 0;
        return 0;
    case 0x1c:
        {
            int fg = (wp != 0 && GetForegroundWindow() == hwnd) ? 1 : 0;
            g_5a7adc = fg;
            if (fg == 0)
                return 0;
        }
        if (g_5a7adc != 0)
            D5W->f504ce0(1, 0);
        return 0;
    case 0x10:
        OutputDebugStringA((const char *)str_received_wm_close);
        break;
    case 0x111:
        if (D5W->f504740(wp) != 0) {
            switch (wp & 0xffff) {
            case 0x67:
                if (D5N != 0)
                    D5N->f4b7870();
                break;
            case 0x68:
                if (D5N != 0)
                    D5N->f4b7940(lp);
                break;
            }
        }
        return 0;
    case 0x100:
        if (app_quit_flag == 0)
            D5W->f5043f0(wp, 0, 0);
        return 0;
    case 0x101:
        if (app_quit_flag == 0)
            D5W->f5043f0(wp, 0, 1);
        return 0;
    case 0x102:
        if (app_quit_flag == 0)
            D5W->f5043f0(wp, 1, 0);
        return 0;
    case 0x200:
    case 0x201:
    case 0x202:
    case 0x203:
    case 0x204:
    case 0x205:
        if (app_quit_flag == 0)
            D5W->f503790(msg, lp & 0xffff, lp >> 16);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}
