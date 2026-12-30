#include "../../include/lom/unit.h"
struct G2rObj {
#include "../../include/lom/lp64.h"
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
    char p[0x24];
    char lom_gap_0[36]; int f28;
    int f447360(int a) __asm__("__ZN4Self18bldg_switch_447360Ei");
};
struct G2rBig {
    int f0;
    char p[0x3fc];
    int f52d160() __asm__("__ZN5G12Z57f52d160Ev");
};
extern int local_player_record_index;
extern G2rBig g_5a7d90[];
struct G2rUs {
    void f4d09a0(int a, lom_svpay b, int c) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
};
extern G2rUs *game_script_vm;
extern int new_location_proc;
extern int g_5a7be8;
struct G2rW {
    G2rObj *f482ac0(int id, int k) __asm__("__ZN9GameState4findEii");
    int net_handle_do_special_building(int *p);
};
int G2rW::net_handle_do_special_building(int *p)
{
    G2rObj *e = f482ac0(p[0], 2);
    if (e == 0)
        return 0;
    e->f447360((LOM_UNSHIFTED("src/eng/449b10_net_handle_do_special_building.cpp:45: []: object of unknown layout"), p[1]));
    int a = g_5a7d90[local_player_record_index].f0;
    int r = e->v15();
    if (r == a) {
        if (e->f28 == g_5a7d90[local_player_record_index].f52d160())
            game_script_vm->f4d09a0(new_location_proc, LOM_GPAY(g_5a7be8), 0);
    }
    return 1;
}
