#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G {
    void *a(int) __asm__("__ZN8Rec58Arr22building_info_list_getEi");
};
extern G g_5cd310;
struct Self {
    void *building_get_info();
};
void *Self::building_get_info()
{
    return g_5cd310.a(PF(this, int, 288));
}
