#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(void *, const char *, const char *, unsigned);
#include "../../include/lom/direct.h"
#include "../../include/lom/types/c_g4cuicall.h"
#define N3HW unsigned
#define N3HP(x) ((void *)(unsigned long)(x))
struct __attribute__((aligned(8))) G10Sn {
    char p[0x26c];
    char lom_gap_0[212]; N3HW hwnd;
    char lom_gap_1[4]; char q[0x2531c - 0x270];
    char lom_gap_2[1228]; G4CUiCall sm;
#ifdef __LP64__
    int win_message_box(const char *text, const char *caption, unsigned type);
#else
    void win_message_box(const char *text, const char *caption, unsigned type);
#endif
};
#ifdef __LP64__
#define LOM_RT int
#define LOM_RETURN return
#else
#define LOM_RT void
#define LOM_RETURN
#endif
LOM_RT G10Sn::win_message_box(const char *text, const char *caption, unsigned type)
{
    sm.cursor_show_system();
    LOM_RETURN MessageBoxA(N3HP(hwnd), text, caption, type);
}
