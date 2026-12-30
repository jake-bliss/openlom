#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
extern G10Cr g_5848c0;
struct G10Fz {
    void spell_def_data_push_field(void *p, int i);
};
void G10Fz::spell_def_data_push_field(void *p, int i)
{
    g_5848c0.f4d61e0(p, i, this);
}
