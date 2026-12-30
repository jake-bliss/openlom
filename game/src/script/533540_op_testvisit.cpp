#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c6.h"
#include "../../include/lom/direct.h"
void __cdecl op_testvisit(GameScript *vm)
{
    struct Fr {
        EngUnit *u;
        int pad[7];
        char buf[52];
        char line[500];
    } f;
    EngUnit *&u = f.u;
    char *line = f.line;
    char *buf = f.buf;
    if (fetch_unit(vm, &u)) {
        int rows = map_height;
        int cols = g_5ae9c4;
        int n = rows * cols;
        if (g_5d3830.cap != n)
            g_5d3830.f531b20(n);
        unsigned long t0 = GetTickCount();
        void *fp = w4c6f539610(g_57447c, str_mode_wb);
        int i = 0;
        if (n > 0) {
            int off = 0;
            do {
                unsigned f = PF(u, unsigned, 168);
                int la = *(int *)((char *)u + (56));
                if (same_region(f, la, i))
                    g_5d3830.b[i] = ((W4c6Cs *)g_5ae958)->f531fb0(i, u);
                else
                    g_5d3830.b[i] = 0x7fffffff;
                i++;
                off += 6;
            } while (i < n);
        }
        unsigned long t1 = GetTickCount();
        g_5d3830.f531c70(*(int *)((char *)u + (56)));
        unsigned long t2 = GetTickCount();
        if (rows > 0) {
            int base = 0;
            do {
                line[0] = 0;
                int o = base;
                int k = cols;
                if (k > 0) {
                    do {
                        int cell = *(int *)((char *)g_5d3830.a + o);
                        char *s;
                        if (cell == 0x7fffffff) {
                            s = g_574478;
                        } else if (cell == 0x7ffffffe) {
                            s = g_574474;
                        } else {
                            if (cell > 999)
                                cell = 999;
                            w4c6f53a090(buf, g_574470, cell);
                            s = buf;
                        }
                        strcat(line, s);
                        o += 4;
                        k--;
                    } while (k != 0);
                }
                w4c6f539580(fp, g_55e438, line);
                base += cols * 4;
                rows--;
            } while (rows != 0);
        }
        unsigned long t3 = GetTickCount();
        w4c6f539580(fp, g_574458, t1 - t0);
        w4c6f539580(fp, g_574440, t2 - t1);
        w4c6f539580(fp, g_57442c, t3 - t2);
        w4c6f5394d0(fp);
    }
}
