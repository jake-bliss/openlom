#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
struct D2Gi {
    int f51b4e0(int x, int z) __asm__("__ZN4D2Gr7f51b4e0Eii");
};
void D2Gr::map_view_enum_bad_faces(D2Vm *v, unsigned tag, int *p)
{
    int x;
    int z = 0;
    if (0 < gh) {
      do {
        x = 0;
        if (0 < gw) {
          do {
            if (((D2Gi *)this)->f51b4e0(x, z) != 2) {
                D2Sv pv;
                int e;
                pv.tag = 1;
                pv.i = x;
                if (v->sp != 0) {
                    D2Sv *st = v->stack;
                    int n = v->sp - 1;
                    v->sp = n;
                    st[n] = pv;
                } else {
                    v->err = 3;
                    v->f4d4550();
                    v->err = 0;
                    v->aux = 0;
                }
                pv.tag = 1;
                pv.i = z;
                if (v->sp != 0) {
                    D2Sv *st = v->stack;
                    int n = v->sp - 1;
                    v->sp = n;
                    st[n] = pv;
                } else {
                    v->err = 3;
                    v->f4d4550();
                    v->err = 0;
                    v->aux = 0;
                }
                v->f4d05e0(tag, p);
                e = v->exit_flag;
                v->exit_flag = v->quit_flag;
                if (e != 0)
                    return;
            }
            x++;
          } while (x < gw);
        }
        z++;
      } while (z < gh);
    }
}
