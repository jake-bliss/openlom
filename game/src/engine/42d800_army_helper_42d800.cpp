#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g6sw.h"
struct ImpSet {
    int w[4];
    char lom_gap_0[16]; void *o[4];
    unsigned w20;
};
struct Self {
    void army_helper_42d800(int a);
};
void Self::army_helper_42d800(int a)
{
    if ((*(G6Sw * *)&((ImpSet *)this)->o[0]))
        (*(G6Sw * *)&((ImpSet *)this)->o[0])->imp_player_set_frame(a);
    if ((*(G6Sw * *)&((ImpSet *)this)->o[1]))
        (*(G6Sw * *)&((ImpSet *)this)->o[1])->imp_player_set_frame(a);
    if ((*(G6Sw * *)&((ImpSet *)this)->o[2]))
        (*(G6Sw * *)&((ImpSet *)this)->o[2])->imp_player_set_frame(a);
    if ((*(G6Sw * *)&((ImpSet *)this)->o[3]))
        (*(G6Sw * *)&((ImpSet *)this)->o[1])->imp_player_set_frame(a);
}
