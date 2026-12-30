#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Lq::map_write_scenario_sprites(void *fp)
{
    int n;
    n = 0;
    if (fp == 0)
        return 0;
    int i = first;
    if (i < cnt) {
        int left = cnt - i;
        Entity **p = items + i;
        do {
            if (*p != 0 && (*p)->class_id == 1)
                n++;
            p++;
            left--;
        } while (left != 0);
    }
    eng_fwrite(&n, 4, 1, fp);
    int k = first;
    int w = 0;
    if (k < cnt) {
        do {
            Entity *e = items[k];
            if (e != 0) {
                int t = e->class_id;
                if (t == 1) {
                    Entity *e2 = items[k];
                    lom_iptr s58 = lom_cld(8, &(*(int *)((char *)e2 + (176))));
                    int s54 = *(int *)((char *)e2 + (168));
                    lom_cst(8, &(*(int *)((char *)e2 + (176))),  (0));
                    eng_fwrite(&t, 4, 1, fp);
                    items[k]->write(fp);
                    lom_cst(8, &(*(int *)((char *)e2 + (168))),  (s54));
                    lom_cst(8, &(*(int *)((char *)e2 + (176))),  (s58));
                    w++;
                    if (w >= n)
                        return 1;
                }
            }
            k++;
        } while (k < cnt);
    }
    return 1;
}
