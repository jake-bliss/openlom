#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#ifdef __LP64__
struct LomSlotDef4235e0 { void *vt; long long f4, f8; int fc; };
#endif
int G1CArmyC::army_unit_count_castable_spells(int idx)
{
    int count = 0;
    char *pl = (owner < 0 || owner >= 16) ? 0 : (char *)&g_state.players[owner];
    if (pl != 0 && idx >= 0 && idx < this->unit_count) {
        int k = 0;
        if (0 < spell_table.cnt) {
            do {
                char *e = spell_table.f4efe80(k);
                if (e != 0 && ((G1CPlrS *)(pl + ( 104 )))->f4beef0(PF(e, int, 116)) == 1) {
                    G1CSlotR *s = (G1CSlotR *)&slots[idx];
                    char *c = s->f521e00();
                    int ok = 0;
#ifdef __LP64__
                    if (s->f525fc0() == 0 && PF(e, int, 100) <= ((LomSlotDef4235e0 *)PF(s, char *, 32))->fc && ((c != 0 && PF(c, int, 56) == PF(e, int, 16)) || s->f4287c0(k) != 0))
#else
                    if (s->f525fc0() == 0 && PF(e, int, 0x38) <= PF(PF(s, char *, 0x14), int, 0xc) && ((c != 0 && PF(c, int, 0x1c) == PF(e, int, 8)) || s->f4287c0(k) != 0))
#endif
                        ok = 1;
                    if (ok != 0)
                        count++;
                }
                k++;
            } while (k < spell_table.cnt);
        }
        return count;
    }
    return 0;
}
