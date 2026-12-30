#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/army_unit.h"
extern char map_add_sprite_oom_message[];
struct E3Q {
    char p00[0x14];
    char lom_gap_0[12]; lom_iptr f14;
    lom_iptr f18;
    lom_iptr f1c;
    int key;
    char lom_gap_1[4]; char p24[0x28];
    E3Q() __asm__("__lom_thisret___ZN5G12St7f526e40Ev");
    ~E3Q() __asm__("__lom_thisret___ZN5G12St7f526e90Ev");
    int unit_slot_init(int, int) __asm__("__ZN5G12Sl14unit_slot_initEij");
char lom_gap_2[16]; };
struct E3U {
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
    char p04[0x18];
    char lom_gap_0[24]; int f1c;
    char lom_gap_1[4]; char p20[8];
    char lom_gap_2[8]; int f28;
    char lom_gap_3[4]; char p2c[0x18];
    char lom_gap_4[24]; lom_iptr f44;
    lom_iptr f48;
    char p4c[0xc];
    char lom_gap_5[12]; lom_iptr f58;
};
struct E3Spr : ArmyUnit {
    E3Spr(int) __asm__("__ZN5ArmyCC1Ei");
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(LOM_SZ32(n), eng_dbg_file, 0x3ef, 0); }
};
struct E3Cs {
    E3U *f482ac0(int, int) __asm__("__ZN9GameState4findEii");
};

int __stdcall map_sprite_add_unit_to_army(int id, int p2, int p3, int p4, int *out)
{
    E3Spr *spr = 0;
    int r;
    E3Cs *cs = (E3Cs *)&g_state;
    E3U *a = cs->f482ac0(id, 1);
    E3U *b = cs->f482ac0(id, 2);
    E3U *c = cs->f482ac0(id, 3);
    int u28;
    int v1;
    int v2;
    *out = -1;
    if (a == 0) {
        if (c == 0 && b == 0)
            { r = 0; goto out; }
    }
    if (a != 0) {
        u28 = lom_cld(8, &(a->f28));
        v1 = lom_cld(8, &(a->f1c));
        spr = LOM_I2P(E3Spr *, a->f58);
        v2 = a->v15();
    }
    if (b != 0) {
        u28 = lom_cld(8, &(b->f28));
        v1 = lom_cld(8, &(b->f1c));
        spr = LOM_I2P(E3Spr *, b->f48);
        v2 = b->v15();
    }
    if (c != 0) {
        u28 = lom_cld(8, &(c->f28));
        v1 = lom_cld(8, &(c->f1c));
        spr = LOM_I2P(E3Spr *, c->f44);
        v2 = c->v15();
    }
    if (spr == 0) {
        spr = new E3Spr(p3);
        if (spr == 0) {
            h54d0f8(map_add_sprite_oom_message);
            { r = 0; goto out; }
        }
        lom_cst(8, &(spr->location),  (v1));
        lom_cst(8, &(spr->id),  (u28));
        if (p3 < 0 || p3 > 0xf)
            lom_cst(8, &(spr->owner),  (v2));
        else
            lom_cst(8, &(spr->owner),  (p3));
        if (a != 0)
            a->f58 = LOM_P2I(spr);
        if (b != 0) {
            b->f48 = LOM_P2I(spr);
            spr->flags |= 0x800000;
        }
        if (c != 0) {
            c->f44 = LOM_P2I(spr);
            spr->flags |= 0x400000;
        }
    }
    if (spr->army_can_add_unit(p2) == 0) {
        if (spr->unit_count != 0)
            { r = 0; goto out; }
        if (spr != 0)
            lom_delete(spr);
        if (a != 0)
            a->f58 = 0;
        if (b != 0)
            b->f48 = 0;
        if (c != 0) {
            c->f44 = 0;
            { r = 0; goto out; }
        }
        { r = 0; goto out; }
    }
    {
    E3Q q;
    if (g_rec_5a8078[local_player_record_index].state == 3)
        q.key = g_5d3344;
    else
        q.key = next_object_uid;
    if (q.unit_slot_init(p2, 0) == 0)
        { r = 0; goto out; }
    next_object_uid = next_object_uid + 1;
    if (g_rec_5a8078[local_player_record_index].state == 3)
        g_5d3344 = g_5d3344 + 1;
    r = spr->army_append_slot(&q);
    q.f14 = 0;
    q.f18 = 0;
    q.f1c = 0;
    spr->city_army = 0;
    spr->vslot11();
    spr->army_sort_slots(0, -1);
    *out = -1;
    int i = 0;
    if (spr->unit_count > 0) {
        int *k = &spr->slots[0].w[14];
        do {
            if (*k == q.key) {
                *out = i;
                break;
            }
            i++;
            k += (30);
        } while (i < spr->unit_count);
    }    }
out:
    return r;
}
