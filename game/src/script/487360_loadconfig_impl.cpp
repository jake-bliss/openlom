#include <stdio.h>
extern "C" FILE *lom_crt_fopen(const char *, const char *);
#define fopen lom_crt_fopen
#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include <stdio.h>
#include "../../include/lom/direct.h"
int W4c3Cfg::f487360()
{
    char *t = (char *)this;
    int fresh = 1;
    int cnt;
    FILE *fp = fopen(g_55b4b8, str_fopen_rb);
    if (fp != 0) {
        c3_fread(t + 0x18, 4, 1, fp);
        c3_fread(t + 0x1c, 4, 1, fp);
        c3_fread(t + 0x20, 4, 1, fp);
        c3_fread(t + 0x24, 4, 1, fp);
        if (lom_cld(8, (int *)(t + (336))) != 0) {
            c3_fread(&cnt, 4, 1, fp);
            int i = 0;
            if (cnt > 0) {
                int off = 0;
                do {
                    c3_fread(*(char **)(t + (336)) + (8) + ((lom_ix(off) - 0) / 12 * 24 + 0), 4, 1, fp);
                    i++;
                    off += 12;
                } while (i < cnt);
            }
            if (cnt < *(int *)(t + (332))) {
                int k = cnt;
                int off = cnt * 12;
                do {
                    k++;
                    lom_cst(8, &(*(int *)(*(char **)(t + (336)) + (8) + ((lom_ix(off) - 0) / 12 * 24 + 0))),  (1));
                    off += 12;
                } while (k < *(int *)(t + (332)));
            }
        }
        if (c3_fread(t + 0x28, 4, 1, fp) == 0)
            *(int *)(t + 0x28) = 0;
        c3_fread(t + (520), 4, 1, fp);
        g_5a8080[local_player_record_index].f0 = *(int *)(t + (520));
        if (c3_fread(t + 8, 0x10, 1, fp) == 1)
            fresh = 0;
        if (c3_fread(&g_586784, 4, 1, fp) != 1)
            g_586784 = 1;
        if (c3_fread(t + (524), 4, 1, fp) != 1)
            *(int *)(t + (524)) = 1;
        if (c3_fread(&g_5d20bc, 4, 1, fp) != 1)
            g_5d20bc = 1;
        fclose(fp);
    }
    if (fresh != 0) {
        CoCreateGuid(t + 8);
        ((W4c3B487220 *)t)->f487220();
    }
    return 1;
}
