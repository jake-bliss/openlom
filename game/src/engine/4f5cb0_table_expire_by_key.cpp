#include "../../include/lom/unit.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/game/records/EntityClass.h"
#include "../../include/lom/types/entity.h"
#include "../../include/lom/game/records/PathMark.h"
#include "../../include/lom/types/aux_base.h"
#include "../../include/lom/types/entity_table.h"
#include "../../include/lom/types/entity_table.h"
struct T : EntityTable {
    int table_expire_by_key(int key);
};
int T::table_expire_by_key(int key)
{
    int r = -1;
    for (int i = 0; i < first_dynamic; i++) {
        if (aux[i].f90 == key) {
            aux[i].f88 = -1;
            unsigned *pf = &aux[i].flags;
            *pf |= 2;
            r = i;
            aux[i].f8c = 0;
            aux[i].f90 = -1;
        }
    }
    return r;
}
