extern "C" void *memset(void *, int, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/types/view_cam.h"
struct Q7Sf {
    void **vt;
};
typedef int(__stdcall *Q7BltFast)(Q7Sf *, int, int, Q7Sf *, int *, int);
typedef int(__stdcall *Q7Blt)(Q7Sf *, int *, int, int, int, int *);
struct Q7Tb {
    void f4f6540(int dx, int dy) __asm__("__ZN11EntityTable9shift_allEii");
};
struct Q7Bx {
    int r[4];
    int fx[25];
};
extern Q7Sf *g_585174;
extern Q7Tb map_entity_table;
#define Q7_FAST(x, y) ((Q7BltFast)g_585174->vt[7])(g_585174, (x), (y), g_585174, b.r, 0)
#define Q7_FILL()                                                              \
    do {                                                                       \
        b.fx[0] = 100;                                                         \
        b.fx[20] = 0;                                                          \
        ((Q7Blt)g_585174->vt[5])(g_585174, b.r, 0, 0, 0x400, b.fx);            \
    } while (0)
int ViewCam::view_scroll_blit(char k)
{
    Q7Bx b;
    volatile int pad[2] = {0, 0};
    int i, best, m, d, a, c;
    switch (k) {
    case 7:
        f200 += f1f0;
        f1fc += f1ec;
        f1b0 = f1ec * 2 - f1dc;
        f1b4 = f1f0 * 2 - f1e0;
        b.r[3] = f1f0 + 0x17f;
        b.r[2] = f1ec + 0x280;
        b.r[1] = 0;
        b.r[0] = 0;
        Q7_FAST(f1ec, f1f0);
        b.r[3] = f1f0;
        b.r[1] = 0;
        b.r[2] = f1ec * 2 + 0x280;
        b.r[0] = 0;
        Q7_FILL();
        b.r[1] = 0;
        b.r[0] = 0;
        b.r[2] = f1ec;
        b.r[3] = f1f0 * 2 + 0x17f;
        Q7_FILL();
        break;
    case 0:
        f200 += f1f0;
        f1b0 = f1ec;
        f1b4 = f1f0 * 2 - f1e0;
        b.r[2] = f1ec * 2 + 0x280;
        b.r[1] = 0;
        b.r[3] = f1f0 + 0x17f;
        b.r[0] = 0;
        Q7_FAST(0, f1f0);
        b.r[1] = 0;
        b.r[3] = f1f0;
        b.r[0] = 0;
        b.r[2] = f1ec * 2 + 0x280;
        Q7_FILL();
        break;
    case 1:
        f200 += f1f0;
        f1b0 = f1dc;
        b.r[0] = f1ec;
        f1fc -= f1ec;
        f1b4 = f1f0 * 2 - f1e0;
        b.r[2] = f1ec * 2 + 0x280;
        b.r[1] = 0;
        b.r[3] = f1f0 + 0x17f;
        Q7_FAST(0, f1f0);
        b.r[3] = f1f0;
        b.r[1] = 0;
        b.r[2] = f1ec * 2 + 0x280;
        b.r[0] = 0;
        Q7_FILL();
        b.r[1] = 0;
        b.r[3] = f1f0 * 2 + 0x17f;
        b.r[0] = f1ec + 0x280;
        b.r[2] = f1ec * 2 + 0x280;
        Q7_FILL();
        break;
    case 2:
        b.r[0] = f1ec;
        f1fc -= f1ec;
        f1b0 = f1dc;
        f1b4 = f1f0;
        b.r[2] = f1ec * 2 + 0x280;
        b.r[3] = f1f0 * 2 + 0x17f;
        b.r[1] = 0;
        Q7_FAST(0, 0);
        b.r[1] = 0;
        b.r[3] = f1f0 * 2 + 0x17f;
        b.r[0] = f1ec + 0x280;
        b.r[2] = f1ec * 2 + 0x280;
        Q7_FILL();
        break;
    case 3:
        f200 -= f1f0;
        f1b0 = f1dc;
        f1b4 = f1e0;
        b.r[2] = f1ec * 2 + 0x280;
        f1fc -= f1ec;
        b.r[0] = f1ec;
        b.r[1] = f1f0;
        b.r[3] = f1f0 * 2 + 0x17f;
        Q7_FAST(0, 0);
        b.r[1] = 0;
        b.r[3] = f1f0 * 2 + 0x17f;
        b.r[0] = f1ec + 0x280;
        b.r[2] = f1ec * 2 + 0x280;
        Q7_FILL();
        b.r[0] = 0;
        b.r[1] = f1f0 + 0x17f;
        b.r[3] = f1f0 * 2 + 0x17f;
        b.r[2] = f1ec * 2 + 0x280;
        Q7_FILL();
        break;
    case 4:
        f200 -= f1f0;
        f1b0 = f1ec;
        b.r[1] = f1f0;
        b.r[2] = f1ec * 2 + 0x280;
        f1b4 = f1e0;
        b.r[3] = f1f0 * 2 + 0x17f;
        b.r[0] = 0;
        Q7_FAST(0, 0);
        b.r[1] = f1f0 + 0x17f;
        b.r[3] = f1f0 * 2 + 0x17f;
        b.r[0] = 0;
        b.r[2] = f1ec * 2 + 0x280;
        Q7_FILL();
        break;
    case 5:
        f1fc += f1ec;
        f200 -= f1f0;
        b.r[1] = f1f0;
        f1b0 = f1ec * 2 - f1dc;
        f1b4 = f1dc;
        b.r[3] = f1f0 * 2 + 0x17f;
        b.r[0] = 0;
        b.r[2] = f1ec + 0x280;
        Q7_FAST(f1ec, 0);
        b.r[1] = 0;
        b.r[0] = 0;
        b.r[2] = f1ec;
        b.r[3] = f1f0 * 2 + 0x17f;
        Q7_FILL();
        b.r[0] = 0;
        b.r[1] = f1f0 + 0x17f;
        b.r[3] = f1f0 * 2 + 0x17f;
        b.r[2] = f1ec * 2 + 0x280;
        Q7_FILL();
        break;
    case 6:
        f1fc += f1ec;
        f1b4 = f1f0;
        f1b0 = f1ec * 2 - f1dc;
        b.r[3] = f1f0 * 2 + 0x17f;
        b.r[1] = 0;
        b.r[0] = 0;
        b.r[2] = f1ec + 0x280;
        Q7_FAST(f1ec, 0);
        b.r[1] = 0;
        b.r[0] = 0;
        b.r[3] = f1f0 * 2 + 0x17f;
        b.r[2] = f1ec;
        Q7_FILL();
        break;
    }
    if (f218) {
        a = f1a4;
        c = f1a8;
        best = 8;
        m = (a ^ (a >> 31)) - (a >> 31);
        d = (c ^ (c >> 31)) - (c >> 31);
        if (d > m)
            m = d;
        for (i = 0; i < 8; i++) {
            int u = dx[i] + a;
            int v = c + dy[i];
            u = (u ^ (u >> 31)) - (u >> 31);
            v = (v ^ (v >> 31)) - (v >> 31);
            if (v > u)
                u = v;
            if (u < m) {
                best = i;
                m = u;
            }
        }
        if (best != 8) {
            f1fc += dx[best];
            f1a4 = a + dx[best];
            f200 += dy[best];
            f1a8 = c + dy[best];
            map_entity_table.f4f6540(dx[best], dy[best]);
        }
    }
    return 1;
}
