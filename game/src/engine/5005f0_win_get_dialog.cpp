#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/lp64.h"
struct __attribute__((aligned(8))) G10Sl2 {
    char p[LOM_WINSZ];
    int dialog_has_items() __asm__("__ZN4G5Ui16dialog_has_itemsEv");
char lom_gap_0[32]; };
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/app_obj.h"
struct G10Tb : AppObj {
    G10Sl2 *win_get_dialog(unsigned h);
};
G10Sl2 *G10Tb::win_get_dialog(unsigned h)
{
    if ((h & 0xff000000) == 0x11000000) {
        int i = h & 0xffffff;
        if (i >= 0 && i < field_25598) {
            if (((G10Sl2 *)((char *)f255a0 + (( lom_ix ( ( i * LOM_WINSZ) ) - 0 ) / 128 * 224 + 0 )))->dialog_has_items())
                return (G10Sl2 *)((char *)f255a0 + (( lom_ix ( ( i * LOM_WINSZ))- 0 ) / 128 * 224 + 0 ) ) ;
        }
    }
    return 0;
}
