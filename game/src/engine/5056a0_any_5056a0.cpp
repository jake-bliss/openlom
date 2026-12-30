#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g6wincall.h"
#include "../../include/lom/types/app_obj.h"
#include "../../include/lom/types/win_rec.h"
struct G10Na : AppObj {
    int any_5056a0(unsigned id);
};
int G10Na::any_5056a0(unsigned id)
{
    WinRec *w = win_get_dialog(id);
    if (w) {
        for (WinRec *n = f25318; n; n = n->next) {
            if (w->dialog_contains_child(LOM_PD32(n, f255a0) + 0x11000000))
                return 1;
        }
    }
    return 0;
}
