#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/types/c_g6wincall.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/win_rec.h"
#include "../../include/lom/types/app_obj.h"
struct G10Lf : AppObj {
    int win_focus_dialog(unsigned h, int x);
};
int G10Lf::win_focus_dialog(unsigned h, int x)
{
    WinRec *n = win_get_dialog(h);
    if (n != 0) {
        WinRec *p = f25318;
        if (n == p) {
            n->dialog_set_focus_item(x);
            return 1;
        }
        WinRec *c = p->next;
        while (c != 0) {
            if (c == n) {
                p->next = c->next;
                n->next = f25318;
                f25318 = n;
                n->dialog_set_focus_item(x);
                return 1;
            }
            p = c;
            c = c->next;
        }
    }
    return 0;
}
