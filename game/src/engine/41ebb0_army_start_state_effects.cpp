#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" int __cdecl sprintf(char *, const char *, ...);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
#include "../../include/lom/direct.h"
#include "../../include/lom/types/sound_manager.h"
extern "C" void *lom_byte_at(void *, long); struct ObA {
    int barter_is_active() __asm__("__ZN9G2aBarter16barter_is_activeEv");
};
struct GsA : GameState {
    int f484e10() __asm__("__ZN5G5GsZ14game_pause_getEv");
};
extern ObA g_584cd4;
extern SoundManager g_585408;
extern int g_5cd2f0;
extern char *g_5cd2f4;
extern int g_5867b0;
extern int g_5867a8;
extern int g_586774;
extern int g_5867a4;
extern int g_5867a0;
extern int g_5867b4;
extern char g_555c08[];
struct ArmyT : ArmyA {
    int f420490() __asm__("__ZN4Self34army_visibility_for_current_playerEv");
    int imp_player_set_sequence(int k) __asm__("__ZN4G6Sw23imp_player_set_sequenceEi");
    void f41efa0(int k) __asm__("__ZN5Ent4114army_set_stateEi");
    int army_start_state_effects(int k);
};
int ArmyT::army_start_state_effects(int k)
{
    char buf[100];
    int v = slots[f50].w[0];
    char *p;
    if (v < 0 || v >= g_5cd2f0 || g_5cd2f4 == 0)
        p = 0;
    else
        p = g_5cd2f4 + ((lom_ix(v * 1000) - 0) / 1000 * 1104 + 0);
    if (p != 0) {
        int s;
        s = (k >= 0 && k < 0x1a) ? *(int *)((char *)lom_byte_at(p, 756) + k * 4) : -1;
        if (s >= 0 && (k == 0 || k == 1) && g_rec_5a8078[local_player_record_index].state != 3) {
            if (((GsA &)g_state).f484e10() == 0 && f420490() != 0) {
                int r = g_584cd4.barter_is_active();
                if (r == 0) {
                    g_5867b0 = r;
                    g_5867a8 = g_586774;
                    g_5867a4 = s;
                    g_5867a0 = lom_cld(8, &(id));
                    g_5867b4 = 1;
                    g_585408.f478c00(s);
                }
            }
        }
    }
    if (k == 2)
        f41efa0(k);
    if (k == 8) {
        sprintf(buf, g_555c08, GetTickCount(), id);
        OutputDebugStringA(buf);
    }
    if (lom_cld(8, &(EF(int, 88))) != 0)
        return ((ArmyT *)EF(void *, 88))->imp_player_set_sequence(k);
    return 0;
}
