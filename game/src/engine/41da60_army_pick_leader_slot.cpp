#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Sl {
    int id;
    int f415470() __asm__("__ZN5ArmyH17unit_slot_is_boatEv");
    int unit_is_leader() __asm__("__ZN5G12Sl14unit_is_leaderEv");
    int f525fc0() __asm__("__ZN5G12Sl7f525fc0Ev");
};
struct __attribute__((aligned(8))) Ent {
    int id;
    char lom_gap_0[4]; char pad0[0xc];
    char lom_gap_1[4]; int x;
    char lom_gap_2[4]; char pad1[0x4c - 0x14];
char lom_gap_3[32]; };
struct Tc {
    int cnt;
    int id;
};
struct ArmyH : ArmyA {
    void army_pick_leader_slot();
};
void ArmyH::army_pick_leader_slot()
{
    int i;
    lom_cst(8, &(this->f50),  (-1));
    for (i = 0; i < this->unit_count; i++) {
        if (((Ent *)((char *)this + (384)))[i].id >= 0 && ((Sl *)&((Ent *)((char *)this + (384)))[i])->f415470() != 0) {
            lom_cst(8, &(this->f50),  (i));
            break;
        }
    }
    if (this->f50 < 0) {
        for (i = 0; i < this->unit_count; i++) {
            if (((Sl *)&((Ent *)((char *)this + (384)))[i])->unit_is_leader() != 0) {
                lom_cst(8, &(this->f50),  (i));
                break;
            }
        }
        if (this->f50 < 0) {
            int best;
            for (i = 0; i < this->unit_count; i++) {
                if (((Sl *)&((Ent *)((char *)this + ( 384 )))[i])->f525fc0() >= 0 && (this->f50 < 0 || ((Ent *)((char *)this + ( 384 )))[i].x > best)) {
                    lom_cst(8, &(this->f50),  (i));
                    best = ((Ent *)((char *)this + (384)))[i].x;
                }
            }
        }
    }
    if (this->f50 < 0) {
        int best;
        int j;
        for (j = 0; j < this->unit_count; j++) {
            if (this->f50 < 0 || ((Ent *)((char *)this + ( 384 )))[j].x > best) {
                lom_cst(8, &(this->f50),  (j));
                best = ((Ent *)((char *)this + (384)))[j].x;
            }
        }
        if (this->f50 < 0) {
            Tc tab[15];
            int n = 0;
            int top = 1;
            lom_cst(8, &(this->f50),  (0));
            for (i = 0; i < ((volatile int *)this)[(38)]; i++) {
                int k;
                for (k = 0; k < n; k++)
                    if (tab[k].id == ((Ent *)((char *)this + (384)))[i].id)
                        break;
                if (k == n) {
                    tab[k].cnt = 1;
                    tab[k].id = lom_cld(8, &(((Ent *)((char *)this + (384)))[i].id));
                    n++;
                } else {
                    int c = ++tab[k].cnt;
                    if (c > top) {
                        top = c;
                        lom_cst(8, &(this->f50),  (i));
                    }
                }
            }
        }
    }
}
