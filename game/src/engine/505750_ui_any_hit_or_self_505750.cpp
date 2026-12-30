#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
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
struct G11Na : AppObj {
    int ui_any_hit_or_self_505750(unsigned id);
};
int G11Na::ui_any_hit_or_self_505750(unsigned id)
{
    WinRec *w = win_get_dialog(id);
    if (w) {
        for (WinRec *n = f25318; n; n = n->next) {
            if (n == w || n->dialog_contains_child(id))
                return 1;
        }
    }
    return 0;
}
