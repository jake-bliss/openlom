#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" int __cdecl sprintf(char *, const char *, ...);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
#include "../../include/lom/types/c_g4cuicall.h"
extern char str_get_dialog_null[];
extern char str_dialog_open_failed[];
extern char str_dialog_already_open[];
struct G10Nk { G10Nk *next; };
struct G10Kw { int dialog_open(G10Nk *prev) __asm__("__ZN5G5Win11dialog_openEl"); };
struct G10Kp {
    char p[0x25318];
    char lom_gap_0[1440]; G10Nk *head;
    G4CUiCall q;
    G10Kw *f5005f0(unsigned id) __asm__("__ZN5G10Tb14win_get_dialogEj");
    int win_open_dialog(unsigned id);
};
int G10Kp::win_open_dialog(unsigned id)
{
    char buf[100];
    G10Kw *w = f5005f0(id);
    if (w == 0) {
        sprintf(buf, str_get_dialog_null, id);
        OutputDebugStringA(buf);
        return 0;
    }
    G10Nk *prev = head;
    G10Nk *n = head;
    for (; n; n = n->next) {
        if (n == (G10Nk *)w) {
            sprintf(buf, str_dialog_already_open, id);
            OutputDebugStringA(buf);
            return 0;
        }
    }
    head = (G10Nk *)w;
    if (w->dialog_open(prev) == 0) {
        sprintf(buf, str_dialog_open_failed);
        OutputDebugStringA(buf);
        head = prev;
        return 0;
    }
    q.tooltip_hide();
    return 1;
}
