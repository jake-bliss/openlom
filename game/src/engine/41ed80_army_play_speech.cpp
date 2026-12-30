#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap22.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_selfarmy41ecf0.h"
#include "../../include/lom/types/sound_manager.h"
struct SQ41ed80 {
    SelfArmy41ecf0 *f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
};
extern SoundManager g_585408;
extern int g_5867a0;
extern int g_5867a4; extern "C" long lom_uslot_off(int i);
extern int g_5867a8;
extern int g_5867b0;
extern int g_5867b4;
extern int g_586778;
struct A41ed80 : Entity {
    void army_play_speech(int a);
};
void A41ed80::army_play_speech(int a)
{
    SelfArmy41ecf0 *r = ((SQ41ed80 *)((char *)this + lom_uslot_off(EF(int, 160))))->f521e00();
    g_5867a0 = -1000;
    g_585408.sound_stop_owner_channels();
    if (r != 0) {
        int v = r->f41ecf0(a);
        if (v >= 0) {
            g_5867b0 = 0;
            g_5867a8 = g_586778;
            g_5867a4 = v;
            g_5867a0 = -1000;
            g_5867b4 = 0;
            g_585408.f478c00(v);
        }
    }
}
