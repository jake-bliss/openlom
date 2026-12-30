#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/lp64.h"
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
struct G10Td : AppObj {
    int win_create_dialog(int a);
};
int G10Td::win_create_dialog(int a)
{
    int i;
    int off = 0;
    for (i = 0; i < field_25598; i++, off += LOM_WINSZ) {
        if (((WinRec *)((char *)f255a0 + ((lom_ix(off) - 0) / 128 * 224 + 0)))->dialog_has_items() == 0)
            break;
    }
    if (i >= cap)
        return -1;
    int v = i + 1;
    if (field_25598 >= v)
        v = field_25598;
    field_25598 = v;
    f255a0[i].dialog_allocate_items(a);
    return i + 0x11000000;
}
