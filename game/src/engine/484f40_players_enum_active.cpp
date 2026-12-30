#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#ifdef __LP64__
extern "C" char *lom_player_at(int i);
#endif
struct G5Un4 { void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv"); void f4d05e0(unsigned a, int *b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue"); };
struct G5GsAA : GameState { void players_enum_active(void *u, unsigned a, int *b); };
void G5GsAA::players_enum_active(void *u, unsigned a, int *b)
{
    int i = 0;
#ifdef __LP64__
    char *pl = lom_player_at(0) + (5920);
#else
    char *pl = (char *)this + 0x6640;
#endif
    do {
        if ((*(unsigned char *)pl & 1) != 0) {
            if (*(int *)((char *)u + (168)) != 0) {
#ifdef __LP64__
                VM_PUSH_LOCALVAL((VmQ *)u, 1, i);
#else
                int base = *(int *)((char *)u + 0x50);
                int k = *(int *)((char *)u + 0x54) - 1;
                *(int *)((char *)u + 0x54) = k;
                *(int *)(base + k * 8) = 1;
                *(int *)(base + 4 + k * 8) = i;
#endif
            } else {
                *(int *)((char *)u + (248)) = 3;
                ((G5Un4 *)u)->f4d4550();
                *(int *)((char *)u + (248)) = 0;
                *(int *)((char *)u + (288)) = 0;
            }
            ((G5Un4 *)u)->f4d05e0(a, b);
            int t = *(int *)((char *)u + (196));
            *(int *)((char *)u + (196)) = *(int *)((char *)u + (200));
            if (t != 0)
                return;
        }
        i++;
#ifdef __LP64__
        pl = lom_player_at(i < 16 ? i : 15) + (5920);
#else
        pl += 0x1d84;
#endif
    } while (i < 16);
}
