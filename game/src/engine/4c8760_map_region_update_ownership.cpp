#define LOM_VIEW_map_terrain_3609 char * ) this + ( 31536
#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
void G9Cv::map_region_update_ownership()
{
#ifdef __LP64__
    static int lom_last_turn = -1;
    if (current_turn != lom_last_turn) {
        lom_last_turn = current_turn;
        lom_dbg_tn("turn", current_turn, 0, 0, 0);
    }
#endif
    G9Ev ev;
    int i = 0;
    lst.f4c5530();
    int n = cnt;
    if (n > 0) {
        do {
            G9Ob *ob = (G9Ob *)tm()->region_map_get_region(i);
            if (ob) {
                int to = ob->f4c8670();
                if (ob->f4c8660() != to) {
                    int from = ob->f4c8660();
                    G9Pl *a = (from < 0 || from >= 16) ? 0 : &pl[from];
                    G9Pl *b = (to < 0 || to >= 16) ? 0 : &pl[to];
                    if (a) {
                        ev.p = 0;
                        ev.q = 0;
                        ev.type = 10;
                        ev.y = current_turn;
                        ev.x = current_turn;
                        ev.v = to;
                        ev.idx = i;
                        ev.z = 1;
                        a->f4bc9c0(&ev);
                    }
                    if (b) {
                        ev.type = 9;
                        ev.v = ob->f4c8660();
                        ev.p = 0;
                        ev.q = 0;
                        ev.idx = i;
                        ev.y = current_turn;
                        ev.x = current_turn;
                        ev.z = 1;
                        b->f4bc9c0(&ev);
                    }
                    ob->i10 = to;
                }
            }
            i++;
        } while (i < n);
    }
}
