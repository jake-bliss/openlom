#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char g_5a9d90[];
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
extern int local_player_record_index;
extern int next_object_uid;
extern int g_5d3344;
#ifdef __LP64__
#define G5_PREC(pu) ((pu) - 1480)
#else
#define G5_PREC(pu) ((pu) - 0x576)
#endif
struct G5Gs84 { int game_new_init_players(int n); };
int G5Gs84::game_new_init_players(int n)
{
    if (0x10 < n)
        return 0;
    *(int *)&g_5aeef4 = 0;
    *(int *)((char *)this + (2560)) = -1;
    lom_cst(8, &(*(int *)((char *)this + (2648))),  (-1));
    lom_cst(8, &(*(int *)((char *)this + (5064))),  (-1));
    *(int *)((char *)this + (29320)) = 0;
    *(int *)((char *)this + (29324)) = 0;
    *(int *)((char *)this + (29408)) = 0;
    *(int *)((char *)this + (29336)) = 0;
    int i = 0;
    unsigned *pu = (unsigned *)((char *)this + (38176));
    do {
        ((Map *)G5_PREC(pu))->f4c10e0();
        int b;
        if (i < n || i == 0xf)
            b = 1;
        else
            b = 0;
        unsigned u;
        if (b != 0)
            u = *pu | 1;
        else
            u = *pu & 0xfffffffe;
        *pu = u;
        i++;
        pu += (2096);
    } while (i < 0x10);
    i = 0;
    char *r = (char *)&g_5a7d90;
    char *w = (char *)this + (32256);
    do {
        if (i < n) {
            ((Map *)r)->f52c720(i);
            ((Map *)w)->f4bbf80(i, -1, -1);
        } else {
            ((Map *)r)->f52c720(-1);
        }
        r += 0x400;
        i++;
        w += (8384);
    } while (LOM_P2I(r) < LOM_P2I(&g_5a9d90));
    local_player_record_index = 0;
    *(int *)((char *)this + (166400)) = 0;
    *(unsigned long *)((char *)this + ( 166408 )) = GetTickCount();
    *(int *)((char *)this + (32140)) = 1;
    *(int *)((char *)this + (32144)) = 0;
    ((Map *)((char *)this + (31312)))->tick_alarm_list_clear();
    ((Map *)((char *)this + (31344)))->turn_alarm_list_clear();
    ((Map *)((char *)this + (31376)))->event_alarm_list_clear();
    ((Map *)((char *)this + (31400)))->f40e220();
    ((Map *)((char *)this + (31424)))->f40e220();
    ((Map *)((char *)this + (31448)))->champion_brain_list_clear();
    if (g_rec_5a8078[local_player_record_index].state != 3 && next_object_uid != 0)
        g_5d3344 = next_object_uid;
    next_object_uid = 0;
    ((Map *)((char *)lom_gv_5cd18c))->polymorph_table_clear();
    ((Map *)((char *)lom_gv_5ccff4))->f4ef2e0();
    ((Map *)((char *)this + (29616)))->free_arrays(1);
    ((Map *)((char *)this + (31536)))->region_map_free();
    *(int *)((char *)this + (169144)) = 1;
    return 1;
}
