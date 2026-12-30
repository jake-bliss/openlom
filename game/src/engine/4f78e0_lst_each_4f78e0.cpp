#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
extern int current_player;
struct G10E4 : Entity {
    void f50cc70() __asm__("__ZN7T50cc7014tsprite_50cc70Ev");
};
struct V4f78e0 {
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
struct G10L4 : EntityTable {
    void lst_each_4f78e0();
};
void G10L4::lst_each_4f78e0()
{
    for (int i = first_dynamic; i <= max_used; i++) {
        Entity *e = slots[i];
        if (e != 0 && e->class_id == 1) {
            int g = current_player;
            if (reinterpret_cast<V4f78e0 *>(e)->v15() == g)
                static_cast<G10E4 *>(e)->f50cc70();
        }
    }
}
