#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap59.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/c_g12sl.h"
struct Nd {
    int a, b, x, c, d;
    lom_iptr next;
};
struct ArmyH : ArmyA {
    void army_tu_415b10(ArmyH *other, int flag);
};
char *f427b80(int) __asm__("__Z12art_type_defi");
void ArmyH::army_tu_415b10(ArmyH *other, int flag)
{
    if (other != 0) {
        int first = 0;
        int k;
        for (k = 0; k < other->unit_count; k++) {
            if (((G12Sl *)(USLOT(other, k)))->f525fc0() >= 0) {
                first = k;
                break;
            }
        }
        int idx = 0;
        int out;
        if (this->unit_count > 0) {
            char *pp = (char *)this + (432);
            do {
                Nd *n = *(Nd **)pp;
                while (n != 0) {
                    char *r = f427b80(n->a);
                    if ((r[(32)] & 0x10) == 0) {
                        int c = n->c;
                        if (this->id < 0)
                            n->d &= 0xffffffe0;
                        g_state.army_transfer_art_slot_4291a0_2(this, idx, other, first, n->c);
                        if (flag != 0) {
                            void *m = ((ArmyUnit *)other)->army_find_artifact_in_units(c, &out);
                            if (m != 0)
                                g_state.army_add_artifact_to_won_list(m);
                        }
                        n = *(Nd **)pp;
                    } else {
                        n = LOM_I2P(Nd *, n->next);
                    }
                }
                idx++;
                pp = lom_slot4c_nextp(pp);
            } while (idx < this->unit_count);
        }
    }
}
