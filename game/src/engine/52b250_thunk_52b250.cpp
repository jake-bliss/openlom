#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/views.h"
struct E4Th1 {
    void thunk_52b250();
    void polymorph_table_clear() __asm__("__ZN5G12LC21polymorph_table_clearEv");
};
void E4Th1::thunk_52b250()
{
    polymorph_table_clear();
}
