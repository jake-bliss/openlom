#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
extern char map_entity_table[];
struct D5Pk {
    char p00[0x18];
    int slots[1];
    void pick_units_52dfa0(int *ids, int n);
};
#define D5TB ((EntityTable *)&map_entity_table)
void D5Pk::pick_units_52dfa0(int *ids, int n)
{
    int lo = D5TB->first_dynamic;
    int hi = D5TB->max_used;
    int cnt = 0;
    int k = 0;
    int list[30];
    Entity *first;
    if (0 < n) {
        do {
            int dup = 0;
            int j = 0;
            if (0 < cnt) {
                int *q = list;
                do {
                    if (*ids == *q) {
                        dup = 1;
                        break;
                    }
                    j++;
                    q++;
                } while (j < cnt);
            }
            Entity *e;
            if (!dup && (e = (Entity *)D5TB->get(*ids)) != 0 && e->class_id == 0) {
                int best = -1;
                int c = lo;
                int pick;
                for (;;) {
                    pick = best;
                    if (c > hi)
                        break;
                    Entity *o = (Entity *)D5TB->get(c);
                    if (o != 0 && o->class_id == 0 && o->owner == e->owner) {
                        pick = c;
                        if (o->id == e->id)
                            break;
                    }
                    c++;
                }
                best = pick;
                first = e;
                if (lo <= best) {
                    int *w = list + cnt;
                    int c2 = best;
                    do {
                        Entity *o = (Entity *)D5TB->get(c2);
                        if (o != 0 && o->class_id == 0 && !e->combat_unit_blocked_flags_407d50() && o->owner == e->owner) {
                            *w = c2;
                            cnt++;
                            w++;
                            if (cnt >= 30)
                                goto done;
                            if (o->ui_find_first_active_431160(0) != 0)
                                break;
                        }
                        c2--;
                    } while (lo <= c2);
                }
                int c3 = best + 1;
                if (c3 <= hi) {
                    int *w = list + cnt;
                    do {
                        Entity *o = (Entity *)D5TB->get(c3);
                        if (o != 0 && o->class_id == 0 && !e->combat_unit_blocked_flags_407d50() && o->owner == e->owner) {
                            if (o->ui_find_first_active_431160(0) != 0)
                                break;
                            *w = c3;
                            cnt++;
                            w++;
                            if (cnt >= 30)
                                goto done;
                        }
                        c3++;
                    } while (c3 <= hi);
                }
            }
            k++;
            ids++;
        } while (k < n);
    }
done:
    if (0 < cnt) {
        int *q = list;
        int *s = slots;
        do {
            Entity *o = (Entity *)D5TB->get(*q);
            if (o != 0 && o->class_id == 0 && !first->combat_unit_blocked_flags_407d50()) {
                o->flags |= 0x20;
                s[-1] = lom_cld(8, &(o->location));
                s[0] = lom_cld(8, &(o->id));
                s[1] = -1;
                *((unsigned char *)o + (104)) |= 2;
            }
            q++;
            s += 3;
            cnt--;
        } while (cnt != 0);
    }
}
