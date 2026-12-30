#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
struct D5N {
    int idx;
    D5N *next;
};
struct D5Dj {
    int *dist;
    int *w;
    int n;
    char lom_gap_0[4]; int pc;
    D5N *cur;
    D5N *prev;
    D5N *list;
    D5N *freel;
    void map_compute_distance_field(int src);
};
extern int *g_5ae970;
#define D5NEW(p) \
    do { \
        p = freel; \
        if (p == 0) \
            p = (D5N *)script_dbg_alloc(8, script_dbg_file, 0x3ef, 0); \
        else { \
            freel = p->next; \
            p->next = 0; \
        } \
    } while (0)
#define D5INS(p, v) \
    do { \
        if (p != 0) { \
            p->idx = v; \
            if (cur == 0 || dist[cur->idx] > dist[v]) { \
                prev = 0; \
                cur = list; \
            } \
            while (cur != 0) { \
                if (dist[cur->idx] >= dist[v]) \
                    break; \
                prev = cur; \
                cur = cur->next; \
            } \
            if (prev == 0) \
                list = p; \
            else \
                prev->next = p; \
            p->next = cur; \
            cur = p; \
        } \
    } while (0)
void D5Dj::map_compute_distance_field(int src)
{
    int i, k;
    D5N *p;
    D5N *l = list;
    if (l != 0) {
        D5N *t = l;
        for (D5N *x = l->next; x != 0; x = t->next)
            t = x;
        t->next = freel;
        freel = l;
    }
    list = 0;
    for (i = 0; i < n; i++) {
        if (w[i] == 0x7fffffff)
            dist[i] = 0x7fffffff;
        else
            dist[i] = 0x7ffffffe;
    }
    dist[src] = 0;
    cur = 0;
    prev = 0;
    do { p = freel; if (p == 0) p = (D5N *)script_dbg_alloc((16), script_dbg_file, 0x3ef, 0); else { freel = p->next; p->next = 0; } } while (0);
    D5INS(p, src);
top:
    p = list;
    if (p == 0)
        return;
    {
        list = p->next;
        src = p->idx;
        if (cur == p || prev == p) {
            cur = 0;
            prev = 0;
        }
        p->next = freel;
        freel = p;
        for (k = 0; k < 8; k++) {
            int v = g_5ae970[src * 8 + k];
            if (v != src && dist[v] == 0x7ffffffe) {
                dist[v] = dist[src] + w[v];
                do { p = freel; if (p == 0) p = (D5N *)script_dbg_alloc((16), script_dbg_file, 0x3ef, 0); else { freel = p->next; p->next = 0; } } while (0);
                D5INS(p, v);
            }
        }
    }
    goto top;
}
