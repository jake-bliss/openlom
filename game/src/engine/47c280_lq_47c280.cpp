#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CLQ::f47c280(void *pv)
{
    int *p = (int *)pv;
    G4CEn *e = g_5aa12c.f485080(p[0], 0x6f);
    if (e != 0 && (~e->f30 & 0x100) != 0) {
        int sv = e->f1c;
        int p5 = p[5];
        if (e->f420890(p5) == 0) {
            p[6] = p[6] | 0x80;
            path_job_push_result(p);
            return;
        }
        if (map_get()->f4b17d0(e, sv, p5, -1) == 0) {
            p[6] = p[6] | 0x80;
            path_job_push_result(p);
            return;
        }
        int n = map_get()->fc0;
        int i = 0;
        p[3] = n;
        if (0 < n) {
            do {
                *((char *)p + i + 0x24) = (char)map_get()->f4b13a0(i);
                i++;
            } while (i < p[3]);
        }
        path_job_push_result(p);
    }
}
