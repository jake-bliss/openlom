#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g4cuicall.h"
#include "../../include/lom/types/c_g6objcall.h"
struct __attribute__((aligned(8))) G10Lw : G6ObjCall {
    G10Lw *next;
    int dialog_close(int a) __asm__("__ZN5G5Win12dialog_closeEi");
};
struct G10Lp {
    char p[0x25318];
    char lom_gap_0[1440]; G10Lw *head;
    G4CUiCall q;
    char p2[0x25634 - 0x2531c - 1];
    char lom_gap_1[308]; int k;
    G10Lw *f5005f0(unsigned id) __asm__("__ZN5G10Tb14win_get_dialogEj");
    int win_close_dialog(unsigned id);
};
int G10Lp::win_close_dialog(unsigned id)
{
    k = 0;
    G10Lw *w = f5005f0(id);
    if (w) {
        G10Lw *cur = head;
        int found = 0;
        G10Lw *prev = 0;
        while (cur) {
            if (cur == w) {
                cur = cur->next;
                found = 1;
                if (prev == 0)
                    head = cur;
                else
                    prev->next = cur;
                break;
            }
            prev = cur;
            cur = cur->next;
        }
        if (found) {
            w->next = 0;
            w->dialog_close(-1);
            if (head)
                head->f4903e0();
            q.tooltip_hide();
            return 1;
        }
    }
    return 0;
}
