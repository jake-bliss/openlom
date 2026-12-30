#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
struct __attribute__((aligned(8))) G10Rc {
    char p[0x44];
    char lom_gap_0[68]; int k44;
    void f4ba1c0(int a) __asm__("__ZN1C14cls8_set_flag2Ei");
};
struct G10Lr : EntityTable {
    void path_marker_clear_all();
};
void G10Lr::path_marker_clear_all()
{
    if (aux != 0) {
        for (int i = 0; i < first_dynamic; i++) {
            ((G10Rc *)((char *)aux + ((lom_ix(i * 0x58) - 0) / 88 * 160 + 0)))->f4ba1c0(0);
            ((G10Rc *)((char *)aux + ((lom_ix(i * 0x58) - 0) / 88 * 160 + 0)))->k44 = -1;
        }
    }
}
