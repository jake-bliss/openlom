#define LOM_BIND_0 __asm__("__ZN4Self16army_dtor_419cd0Ej")
#define LOM_BIND_1 __asm__("__ZN5ArmyC6vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN5ArmyC6vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN5ArmyC6vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN5ArmyC6vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN5ArmyC6vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN5ArmyC6vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN5ArmyC6vslot8EPv")
#define LOM_BIND_10 __asm__("__ZN5ArmyC7vslot10El")
#define LOM_BIND_11 __asm__("__ZN5ArmyC7vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN5ArmyC7vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN5ArmyC7vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN5ArmyC7vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN5ArmyC7vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN5ArmyC7vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN5ArmyC7vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN5ArmyC7vslot19Ev")
extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
 
 
 
 
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/army_unit.h"

#include "../../include/lom/direct.h"
struct ImpBlk {
    int w[4];
    char lom_gap_0[16]; void *o[4];
    unsigned w20;
};
struct __attribute__((aligned(8))) B10bB44 {
    int d[34];
    B10bB44 &operator=(const B10bB44 &s)
    {
        *(Blk44 *)this = *(const Blk44 *)&s;
        lom_cst(8, &(d[(22)]),  (0));
        return *this;
    }
};
struct B10bCp {
    B10bB44 base;
    int f44; char lom_gap_0[4]; int  f48; char lom_gap_1[4]; int  unit_count; char lom_gap_2[4]; int  f50; char lom_gap_3[4]; int  f54; char lom_gap_4[4]; int  f58; char lom_gap_5[4]; int  f5c; int  f60; int  f64;
    Blk58 blk68;
    int fc0;
    Blk4c slots[15];
    int f538; char lom_gap_6[4]; int  f53c; int  f540; int  f544; int  f548; int  f54c; int  f550; int  f554; int  f558;
    Blk0c blk55c;
    ImpBlk blk568;
    void *f58c;
    int f590; int  f594;
    void *f598;
    int f59c; int  f5a0; int  f5a4; int  f5a8;
    char f5ac;
    char lom_gap_7[7]; int f5b0; char lom_gap_8[4]; int  f5b4; int  f5b8; int  f5bc; int  f5c0; int  f5c4;
    char f5c8;
    int f5cc;
    char f5d0;
    int f5d4;
    char f5d8;
    void f411760() __asm__("__ZN5ArmyH14army_tu_411760Ev");
    B10bCp *f418f10(const B10bCp *s) __asm__("__ZN7Base44c21army_copy_base_418f10EPKS_");
    B10bCp *f419d00(const B10bCp *s) __asm__("__ZN6ArmyCp18army_copy_snapshotEPKS_");
};
#define B10B_TAIL(D, s) do { \
        (D).f44 = (s)->f44; \
        (D).f48 = (s)->f48; \
        (D).unit_count = (s)->unit_count; \
        (D).f50 = (s)->f50; \
        (D).f54 = (s)->f54; \
        (D).f58 = (s)->f58; \
        (D).f5c = (s)->f5c; \
        (D).f60 = (s)->f60; \
        (D).f64 = (s)->f64; \
        (D).blk68 = (s)->blk68; \
        (D).fc0 = (s)->fc0; \
        for (int i_ = 0; i_ < 15; i_++) (D).slots[i_] = (s)->slots[i_]; \
        (D).f538 = (s)->f538; \
        (D).f53c = (s)->f53c; \
        (D).f540 = (s)->f540; \
        (D).f544 = (s)->f544; \
        (D).f548 = (s)->f548; \
        (D).f54c = (s)->f54c; \
        (D).f550 = (s)->f550; \
        (D).f554 = (s)->f554; \
        (D).f558 = (s)->f558; \
        (D).blk55c = (s)->blk55c; \
        (D).blk568 = (s)->blk568; \
        (D).f58c = (s)->f58c; \
        (D).f590 = (s)->f590; \
        (D).f594 = (s)->f594; \
        (D).f598 = (s)->f598; \
        (D).f59c = (s)->f59c; \
        (D).f5a0 = (s)->f5a0; \
        (D).f5a4 = (s)->f5a4; \
        (D).f5a8 = (s)->f5a8; \
        (D).f5ac = (s)->f5ac; \
        (D).f5b0 = (s)->f5b0; \
        (D).f5b4 = (s)->f5b4; \
        (D).f5b8 = (s)->f5b8; \
        (D).f5bc = (s)->f5bc; \
        (D).f5c0 = (s)->f5c0; \
        (D).f5c4 = (s)->f5c4; \
        (D).f5c8 = (s)->f5c8; \
        (D).f5cc = (s)->f5cc; \
        (D).f5d0 = (s)->f5d0; \
        (D).f5d4 = (s)->f5d4; \
        (D).f5d8 = (s)->f5d8; \
    } while (0)
#define B10B_CP(D, s) ((D) = *(s))
extern B10bCp g_5ab344, g_5ab920, g_5abefc, g_5ac4d8, g_5acab4, g_5ad090;
extern int g_5adc48, g_5adc4c;
extern Map g_5ae958;
struct B10bRd : ArmyA {
    int f4122a0(void *fp) __asm__("__ZN5ArmyR9army_readEPv");
    void f41da60() __asm__("__ZN5ArmyH21army_pick_leader_slotEv");
    void f4117f0(int) __asm__("__ZN5ArmyH14army_tu_4117f0Ej");
    const B10bCp *cp() { return (const B10bCp *)this; }
};
struct ArmyC : B10bRd {
    virtual int vslot9(void *fp);
};
int ArmyC::vslot9(void *fp)
{
    f4122a0(fp);
    unsigned fl = flags;
    if (!(~fl & 0x100)) {
        if (!(fl & 0x1800000)) {
            if (owner == combat_attacker_player) {
                f41da60();
                g_5ab344.f411760();
                B10B_CP(g_5ab344, cp());
                g_5ab344.base.d[(20)] = -6;
            } else if (owner == combat_defender_player) {
                f41da60();
                g_5ab920.f411760();
                B10B_CP(g_5ab920, cp());
                g_5ab920.base.d[(20)] = -7;
            }
        } else {
            g_5ab920.f411760();
            B10B_CP(g_5ab920, cp());
        }
        f4117f0(0);
        lom_delete(this);
        return 1;
    }
    Entity *o;
    if (fl & 0x400000) {
        if (fl & 0x800)
            goto place;
        o = g_state.find(g_objectofcombat, 3);
        if (o == 0) {
            OutputDebugStringA("********** ARMY_FROM_CITY with no City *******!!\r\n");
            lom_delete(this);
            return 1;
        }
        if (o->city_army) {
            ((B10bCp *)o->city_army)->f411760();
            lom_delete(o->city_army);
            o->city_army = 0;
        }
        o->city_army = this;
        lom_cst(8, &(id),  (lom_cld(8, &(o->id))));
        if (flags & 0x400) {
            g_5ac4d8.f418f10(cp());
            do { (g_5ac4d8).f44 = lom_cld(8, &((cp())->f44)); (g_5ac4d8).f48 = lom_cld(8, &((cp())->f48)); (g_5ac4d8).unit_count = lom_cld(8, &((cp())->unit_count)); (g_5ac4d8).f50 = lom_cld(8, &((cp())->f50)); (g_5ac4d8).f54 = lom_cld(8, &((cp())->f54)); (g_5ac4d8).f58 = lom_cld(8, &((cp())->f58)); (g_5ac4d8).f5c = (cp())->f5c; (g_5ac4d8).f60 = (cp())->f60; (g_5ac4d8).f64 = (cp())->f64; (g_5ac4d8).blk68 = (cp())->blk68; (g_5ac4d8).fc0 = (cp())->fc0; for (int i_ = 0; i_ < 15; i_++) (g_5ac4d8).slots[i_] = (cp())->slots[i_]; (g_5ac4d8).f538 = lom_cld(8, &((cp())->f538)); (g_5ac4d8).f53c = (cp())->f53c; (g_5ac4d8).f540 = (cp())->f540; (g_5ac4d8).f544 = (cp())->f544; (g_5ac4d8).f548 = (cp())->f548; (g_5ac4d8).f54c = (cp())->f54c; (g_5ac4d8).f550 = (cp())->f550; (g_5ac4d8).f554 = (cp())->f554; (g_5ac4d8).f558 = (cp())->f558; (g_5ac4d8).blk55c = (cp())->blk55c; (g_5ac4d8).blk568 = (cp())->blk568; (g_5ac4d8).f58c = (cp())->f58c; (g_5ac4d8).f590 = (cp())->f590; (g_5ac4d8).f594 = (cp())->f594; (g_5ac4d8).f598 = (cp())->f598; (g_5ac4d8).f59c = (cp())->f59c; (g_5ac4d8).f5a0 = (cp())->f5a0; (g_5ac4d8).f5a4 = (cp())->f5a4; (g_5ac4d8).f5a8 = (cp())->f5a8; (g_5ac4d8).f5ac = (cp())->f5ac; (g_5ac4d8).f5b0 = lom_cld(8, &((cp())->f5b0)); (g_5ac4d8).f5b4 = (cp())->f5b4; (g_5ac4d8).f5b8 = (cp())->f5b8; (g_5ac4d8).f5bc = (cp())->f5bc; (g_5ac4d8).f5c0 = (cp())->f5c0; (g_5ac4d8).f5c4 = (cp())->f5c4; (g_5ac4d8).f5c8 = (cp())->f5c8; (g_5ac4d8).f5cc = (cp())->f5cc; (g_5ac4d8).f5d0 = (cp())->f5d0; (g_5ac4d8).f5d4 = (cp())->f5d4; (g_5ac4d8).f5d8 = (cp())->f5d8; } while (0);
            return 1;
        }
        g_5adc4c = lom_cld(8, &(o->id));
        return 1;
    }
    if (fl & 0x1000000) {
        if (fl & 0x800)
            goto place;
        o = g_state.find(g_objectofcombat, 1);
        if (o == 0) {
            OutputDebugStringA("********** SPRITE_ARMY with no Tree *******!!\r\n");
            lom_delete(this);
            return 1;
        }
        if (PF(o, B10bCp *, 176))
            PF(o, B10bCp *, 176)->f411760();
        PF(o, B10bRd *, 176) = this;
    } else {
        if (!(fl & 0x800000) || (fl & 0x800))
            goto place;
        o = g_state.find(g_objectofcombat, 2);
        if (o == 0) {
            OutputDebugStringA("********** BUILDING_ARMY with no Building *******!!\r\n");
            lom_delete(this);
            return 1;
        }
        if (PF(o, B10bCp *, 144))
            PF(o, B10bCp *, 144)->f411760();
        PF(o, B10bRd *, 144) = this;
    }
    lom_cst(8, &(id),  (lom_cld(8, &(o->id))));
    if (flags & 0x400) {
        g_5ac4d8.f419d00(cp());
        return 1;
    }
    g_5adc4c = lom_cld(8, &(o->id));
    return 1;
place:
    g_5ae958.insert_entity(this, location);
    fl = lom_cld(8, &(flags));
    if (fl & 0x400) {
        if (owner == combat_attacker_player) {
            g_5abefc.f419d00(cp());
            return 1;
        }
        if (owner == combat_defender_player)
            g_5ac4d8.f419d00(cp());
        return 1;
    }
    if (fl & 0x800) {
        if (army().f5b0 != -1 && owner != army().f5b8) {
            lom_cst(8, &(flags),  (fl & ~0x800));
            return 1;
        }
        if (owner == combat_attacker_player) {
            g_5acab4.f419d00(cp());
            return 1;
        }
        if (owner == combat_defender_player)
            g_5ad090.f419d00(cp());
        return 1;
    }
    if (owner == combat_attacker_player) {
        g_5adc48 = lom_cld(8, &(id));
        return 1;
    }
    if (owner == combat_defender_player)
        g_5adc4c = lom_cld(8, &(id));
    return 1;
}

__asm__(".weak_definition __ZTV5ArmyC");
