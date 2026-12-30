#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char g_556604[];
struct Q {
    void e(const char *) __asm__("__ZN4G9Sx26script_raise_error_messageEPc");
};
struct G {
    int m(Q *, int, void *) __asm__("__ZN10FieldTable7pop_idxEP10GameScriptiPv");
};
extern G g_578f60;
struct Self {
    void building_set_data_field(Q *a, int b);
};
void Self::building_set_data_field(Q *a, int b)
{LOM_UNSHIFTED("src/eng/440c80_net_handle_set_building_data.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as A:__ZN4Self23building_set_data_fieldEP1Qi:t");
    if (!g_578f60.m(a, b, this))
        a->e((const char *)&g_556604);
    if (b == 8) {
        lom_cst(8, &(PF(this, int, 264)),  (-1));
        lom_cst(8, &(PF(this, int, 272)),  (0));
    }
}
