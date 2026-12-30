#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p4.h"
#include "../../include/lom/lp64.h"
void __cdecl op_cpr(GameScript *vm)
{
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        int i = 0;
        u->flags &= 0xfffffeff;
        if (0 < W4A4_I(u, 152)) {
            int off = 0;
            do {
#ifdef __LP64__
                int *n = (int *)(LOM_P2I(u) + ( ( lom_ix ( off ) - 0 ) / 76 * 120 + 0 ) + ( 392 ));
                if (*n < 1)
                    *n = 1;
#else
                if (*(int *)(LOM_P2I(u) + off + 0xc8) < 1)
                    *(int *)(LOM_P2I(u) + off + 0xc8) = 1;
#endif
                if (((W4a4B525f10 *)(LOM_P2I(u) + ( ( lom_ix ( off ) - 0 ) / 76 * 120 + 0 ) + ( 384 )))->unit_is_leader() != 0 && g_rec_5a8078[local_player_record_index].state == 3) {
                    if (W4A4_I(u, 144) == combat_attacker_player)
                        g_5ae8a4 = 0;
                    else if (W4A4_I(u, 144) == combat_defender_player)
                        g_5ae8a8 = 0;
                }
                i++;
                off += 0x4c;
            } while (i < W4A4_I(u, 152));
        }
        lom_cst(8, &(PF(u, int, 72)),  (2));
        ((W4a4B41efa0 *)u)->f41efa0(2);
    }
}
