#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
#include "../../include/lom/lp64.h"
void D2Ev::f51c320()
{
    struct __attribute__((aligned(8))) Fr {
        D2Sv sv;
        int z;
        int val;
    } f;
    if (fb8 >= 0) {
        int again = fbc;
        if (fbc == 0) {
            f51d200(&f.sv, 5);
            game_script_vm->f4d09a0(f.sv.tag, LOM_SVSTORED(f.sv.i), 1);
            D2Vm *v = game_script_vm;
            unsigned tag;
            if (v->sp < v->lim) {
                int i = ++v->sp;
                tag = lom_cld(8, &(v->stack[i - 1].tag));
                f.val = lom_cld(8, &(v->stack[i - 1].i));
            } else {
                v->err = 6;
                v->f4d4550();
                v->err = 0;
                v->aux = 0;
                tag = 0;
            }
            int res = f.val;
            switch (tag & 0xff) {
            case 4:
                res = (int)*(float *)&f.val;
                break;
            case 2:
                res = f.val >> 8;
                break;
            default:
                v->err = 0xe;
                v->f4d4550();
                v->err = 0;
                v->aux = 0;
                res = 0;
                break;
            case 1:
                break;
            }
            if (res == 0)
                goto done;
            fbc = 1;
        }
        f51d200(&f.sv, again ? 7 : 6);
        game_script_vm->f4d09a0(f.sv.tag, LOM_SVSTORED(f.sv.i), 0);
    }
done:
    f51c6b0();
}
