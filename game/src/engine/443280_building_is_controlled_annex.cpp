#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct V {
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
struct Self;
struct GS {
    Self *find(int, int) __asm__("__ZN9GameState4findEii");
};
extern GS g_5aa12c;
struct Self : V {
    int building_is_controlled_annex();
    V *walk() __asm__("__ZN4Self17building_get_cityEv");
};
int Self::building_is_controlled_annex()
{LOM_UNSHIFTED("src/eng/443280_building_is_controlled_annex.cpp: view parted flow: V:__ZN4Self28building_is_controlled_annexEv:q~2:51788@src/eng/443280_building_is_controlled_annex.cpp + 0x0 as T:B13@src/eng/43e910_building_enum_possible.cpp"); LOM_UNSHIFTED("src/eng/443280_building_is_controlled_annex.cpp: view parted flow: V:__ZN4Self28building_is_controlled_annexEv:q~5:51788@src/eng/443280_building_is_controlled_annex.cpp + 0x0 as T:B13@src/eng/43e910_building_enum_possible.cpp");
    Self *q = this;
    Self *s;
    int v;
    for (;;) {
        v = ( lom_cld ( 8 , & PF(q, int, 176 ) ));
        switch (v) {
        case 9:
        case 10:
        case 12: {
            s = g_5aa12c.find(PF(q, int, 256), 2);
            if (s && s->v15() == q->v15()) {
                q = s;
                continue;
            }
            V *p = q->walk();
            if (p && p->v15() == q->v15())
                return 1;
            return 0;
        }
        case 13:
            return 1;
        case 14: {
            s = g_5aa12c.find(PF(q, int, 256), 2);
            if (s && s->v15() == q->v15()) {
                q = s;
                continue;
            }
            return 0;
        }
        default:
            return 0;
        }
    }
}
