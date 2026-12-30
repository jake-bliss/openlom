#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"

#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g12z5.h"
#include "../../include/lom/types/c_R1k.h"
extern char game_script_vm[];
extern char g_5aa12c[];
extern char player_table[];
extern int local_player_record_index;
extern int new_location_proc;
extern int g_5a7be8;
extern R1k g_rec_5a7d90[];
struct Cb {
    void f429150(int, int, int, int, int) __asm__("__ZN5G1DGs22army_transfer_artifactEiiiii");
    char *f485080(int, int) __asm__("__ZN9GameState11lookup_armyEii");
};
struct Ph {
    void army_restore_from_prisoner() __asm__("__ZN5G8Ent26army_restore_from_prisonerEv");
    void f420630() __asm__("__ZN5ArmyH18army_eval_strengthEv");
};
struct Nd {
    int a, b, x, c, d;
    lom_iptr next;
};
static inline char *getpl(int ow)
{
    if (ow < 0 || ow >= 0x10)
        return 0;
    return (char *)&player_table + ((lom_ix(ow * 0x1d84) - 0) / 7556 * 8384 + 0);
}
struct ArmyH : ArmyUnit {
    int army_apply_slot_moves(int idx);
    int f41e310(int, int, int *, int *) __asm__("__ZN4Self14army_tu_41e310EiiPiS0_");
    int f41e380(int, int *, int *) __asm__("__ZN4Self14army_tu_41e380Eill");
    int army_has_prisoners() __asm__("__ZN5G8Ent18army_has_prisonersEv");
    int f4164e0(int, int) __asm__("__ZN5ArmyH16army_remove_slotEii");
    unsigned f420560() __asm__("__ZN4Self14army_tu_420560Ev");
};
int ArmyH::army_apply_slot_moves(int idx)
{
    if (idx < 0 || idx >= unit_count)
        return 0;
    char *sl = (char *)this + ((lom_ix(idx * 0x4c) - 0) / 76 * 120 + 0);
    if ((PF(sl, unsigned char, 448) & 1) == 0) {
        char *pl = getpl(owner);
        if (pl != 0) {
            PF(pl, int, 3408) = PF(pl, int, 3408) + 0x100;
            PF(pl, unsigned, 5920) = PF(pl, unsigned, 5920) | 0x40;
        }
    }
    Nd *n = PF(sl, Nd *, 432);
    int x, y;
    while (n != 0) {
        if (f41e310(n->c, idx, &x, &y))
            ((Cb *)&g_5aa12c)->f429150(owner, idx, x, y, n->c);
        else if (f41e380(n->c, &x, &y))
            ((Cb *)&g_5aa12c)->f429150(owner, idx, x, y, n->c);
        n = LOM_I2P(Nd *, n->next);
    }
    int lk = -1;
    if (army_has_prisoners())
        lk = f5b4;
    if (f4164e0(idx, 1) && lk != -1) {
        Ph *p = (Ph *)((Cb *)&g_5aa12c)->f485080(lk, 0x2f);
        p->army_restore_from_prisoner();
        f5b4 = -1;
        p->f420630();
        return 1;
    }
    if (f420560() && (PF(this, unsigned char, 96) & 0x20) && owner == g_rec_5a7d90[local_player_record_index].state
        && id == ((G12Z5 *)&g_rec_5a7d90[local_player_record_index])->f52d160())
        PF(LOM_P2I(&game_script_vm), GameScript *, 0)->exec_checked(new_location_proc, LOM_GPAY(g_5a7be8), 0);
    return 1;
}
