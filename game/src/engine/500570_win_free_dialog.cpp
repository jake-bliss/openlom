#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/lp64.h"
struct G10Sl3 {
    char p[LOM_WINSZ];
    int dialog_has_items() __asm__("__ZN4G5Ui16dialog_has_itemsEv");
    void dialog_destroy_items() __asm__("__ZN4G5Ui20dialog_destroy_itemsEv");
};
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/app_obj.h"
struct G10Tc : AppObj {
    G10Sl3 *f5005f0(unsigned h) __asm__("__ZN5G10Tb14win_get_dialogEj");
    int win_free_dialog(unsigned h);
};
int G10Tc::win_free_dialog(unsigned h)
{
    G10Sl3 *s = f5005f0(h);
    if (s == 0)
        return 0;
    s->dialog_destroy_items();
    for (int i = field_25598 - 1; i >= 0; i--) {
        if (((G10Sl3 *)((char *)f255a0 + (( lom_ix ( ( i * LOM_WINSZ) ) - 0 ) / 128 * 224 + 0 )))->dialog_has_items()) {
            field_25598 = i + 1;
            return 1;
        }
    }
    field_25598 = 0;
    return 1;
}
