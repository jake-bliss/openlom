#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct PlX : Player {
    void f4bb140(void *a) __asm__("__ZN4G8Tn7f4bb140EPv");
};
struct Q4176d0 {
    void path_pool_release_path(int *p) __asm__("__ZN7G1CRuns22path_pool_release_pathEPi");
};
extern int g_5867a0;
extern Q4176d0 path_step_pool;
struct A4176d0 {
    ~A4176d0(); virtual void scalar_dtor_slot(unsigned);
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
    virtual void v12(int a, int b);
    int f419440() __asm__("__ZN5ArmyS21army_slot_flag_419440Ev");
    void f41efa0(int a) __asm__("__ZN5Ent4114army_set_stateEi");
    void army_tu_4176d0(int flag);
};
void A4176d0::army_tu_4176d0(int flag)
{
    g_5867a0 = ( lom_cld ( 8 , & PF(this, int, 80 ) ));
    int cur = PF(this, int, 2212);
    lom_cst(8, &(PF(this, int, 176)),  (0));
    PF(this, int, 184) = 0;
    PF(this, int, 188) = 0;
    PF(this, int, 2208) = -1;
    if (cur >= 0) {
        int o = PF(this, int, 144);
        PlX *pl = (o >= 0 && o < 16) ? (PlX *)&g_state.players[o] : 0;
        if (pl)
            pl->f4bb140(this);
    }
    int *r = &PF(this, int, 2184);
    int r0 = *r;
    PF(this, int, 2212) = -1;
    if (r0 >= 0)
        path_step_pool.path_pool_release_path(r);
    PF(this, int, 2204) = ( lom_cld ( 8 , & PF(this, int, 56 ) ));
    PF(this, unsigned, 96) &= 0xffffefaf;
    if (!f419440() && (PF(this, int, 2200) == 0 || PF(this, int, 2200) == 1)) {
        lom_cst(8, &(PF(this, int, 72)),  (2));
        v12(2, -1);
        f41efa0(2);
        return;
    }
    if (flag && !f419440()) {
        int k = PF(this, int, 2200);
        if (k == 3 || k == 4 || k == 0xe || k == 5 || k == 0xd) {
            lom_cst(8, &(PF(this, int, 72)),  (2));
            v12(2, -1);
            f41efa0(2);
        }
    }
}
