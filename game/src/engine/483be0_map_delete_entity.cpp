#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char g_5a7a14[];
struct G5VE {
    ~G5VE(); virtual void scalar_dtor_slot(unsigned);
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17(void *p);
    int class_id;
    char lom_gap_0[4]; char pad[0x30 - 8];
    int loc;
};
struct G5MapD { void f4a6d70(void *e, int loc) __asm__("__ZN3Map6unlinkEP6Entityi"); };
void __cdecl f47cc50(void *e) __asm__("__Z21follower_pool_releaseP7T47cc50");
struct G5GsG : GameState { void map_delete_entity(G5VE *e); };
void G5GsG::map_delete_entity(G5VE *e)
{
    *((unsigned char *)e + (104)) |= 2;
    e->s17(g_5a7a14);
    ((G5MapD *)((char *)this + (29616)))->f4a6d70(e, *(int *)((char *)e + (56)));
    map.table.entity_table_unlink(*(int *)((char *)e + (80)));
    if (e->class_id != 7) {
        if (e != 0)
            lom_delete(e);
    } else
        f47cc50(e);
}
