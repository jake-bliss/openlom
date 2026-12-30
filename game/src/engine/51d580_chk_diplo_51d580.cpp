#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/types/c_g9obcall.h"
struct __attribute__((aligned(8))) D2Dse {
    char pad[8];
    unsigned char f;
    char pad2[0x88 - 9];
char lom_gap_0[16]; };
struct __attribute__((aligned(8))) D2Dtb {
    char pad[0xd28];
    char lom_gap_0[72]; D2Dse arr[16];
    char pad2[0x1d84 - 0xd28 - 16 * 0x88];
};
struct D2Dun {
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
    char pad[0x1c - 4];
    char lom_gap_0[24]; int f1c;
};
struct __attribute__((aligned(8))) D2Dk {
    char pad[0x68];
    char lom_gap_0[60]; int cur;
    G9Tm *region_map_get() __asm__("__ZN4G9Ob14region_map_getEv");
    int f51c100(G9ObCall *o) __asm__("__ZN5G11Ck10chk_51c100EP6G11Obj");
    int chk_diplo_51d580(D2Dun *u);
};
int D2Dk::chk_diplo_51d580(D2Dun *u)
{
    int id = u->f1c;
    G9Tm *tm = region_map_get();
    G9ObCall *o = (G9ObCall *)tm->region_map_get_region(tm->region_map_id_at_cell(id));
    if (f51c100(o) == 0)
        return 1;
    int i = cur;
    if (u->v15() == i)
        return 1;
    D2Dtb *t = (i >= 0 && i < 16) ? (D2Dtb *)&player_table[i] : 0;
    if (t == 0) {
        g_584ae8.f5047d0("no player");
        return 0;
    }
    int j = u->v15();
    D2Dse *s = (j >= 0 && j < 16) ? &t->arr[j] : 0;
    if (s != 0) {
        if (s->f & 0x20)
            return 1;
        if (o->f4c8660() == u->v15() && (s->f & 2))
            return 1;
        if (o->f4c8660() != cur && (s->f & 8))
            return 1;
    }
    return 0;
}
