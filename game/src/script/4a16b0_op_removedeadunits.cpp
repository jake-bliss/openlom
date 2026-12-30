#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w4a_p1.h"
#include "../../include/lom/uslot.h"
struct W4a1Ent { char p[0xc4]; W4a1B521f30 s[1]; };
void __cdecl op_removedeadunits(GameScript *vm)
{
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        unsigned mask = 0;
        int i = 0;
        if (0 < LOM_UCOUNT(u)) {
            do {
                if (((W4a1B521f30 *)(USLOT(u, i)))->unit_health_percent() <= 0)
                    mask |= 1 << i;
                i++;
            } while (i < LOM_UCOUNT(u));
        }
        if (mask != 0)
            ((W4a1B41e1b0 *)g_5aa12c)->f41e1b0(u->real_id, mask);
    }
}
