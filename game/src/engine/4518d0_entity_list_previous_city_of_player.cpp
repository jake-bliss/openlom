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
struct V4518d0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual int v15();
};
struct T4518d0 : EntityTable {
    int entity_list_previous_city_of_player(int b, int a);
};
int T4518d0::entity_list_previous_city_of_player(int b, int a)
{
    int r = -1;
    if (slots != 0) {
        int s = a - 1;
        if (s < 0)
            s = lom_cld(8, &(max_used));
        int i;
        for (i = s; i >= 0; i--) {
            Entity *e = slots[i];
            if (e != 0 && e->class_id == 3 && reinterpret_cast<V4518d0 *>(e)->v15() == b) {
                r = i;
                break;
            }
        }
        if (r == -1) {
            for (i = lom_cld(8, &(max_used)); i >= s; i--) {
                Entity *e = slots[i];
                if (e != 0 && e->class_id == 3 && reinterpret_cast<V4518d0 *>(e)->v15() == b) {
                    r = i;
                    break;
                }
            }
        }
    }
    return r;
}
