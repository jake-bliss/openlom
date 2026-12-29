#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/c_g10fl.h"
extern "C" void lom_trail(const char *);
struct G5GsY : GameState { void set_phase_flag_484dc0(int v); };
void G5GsY::set_phase_flag_484dc0(int v)
{
    if (*(int *)((char *)this + (32248)) != v) {
        lom_trail(v ? "game paused" : "game running");
        *(int *)((char *)this + (32248)) = v;
        if (v == 0) {
            char *e = ((G10Fl *)((char *)this + (29656)))->f4fbe60(0, 0);
            while (e != 0) {
                e[(104)] |= 2;
                e = ((G10Fl *)((char *)this + (29656)))->f4fbe60(e, 0);
            }
        }
    }
}
