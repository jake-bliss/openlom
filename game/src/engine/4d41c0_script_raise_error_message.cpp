#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#ifdef _WIN32
extern "C" void *lom_op_fn;
extern "C" int lom_err_code;
extern "C" const char *lom_sx_op_name(void *, void *);
extern "C" void lom_trail_error(int, const char *, const char *);
#endif
void G9Sx::script_raise_error_message(char *msg)
{
#ifdef _WIN32
    lom_trail_error(lom_err_code, lom_op_fn ? lom_sx_op_name(this, lom_op_fn) : 0, msg);
    lom_err_code = 0;
#endif
    struct Fr { int line; int  col; G9V2 v; } f;
    char *b = (char *)this;
    b[(3120)] = 0;
    int i = *(int *)(b + (2296)) - 1;
    *(int *)(b + (3580)) = 0;
    *(int *)(b + (3584)) = 0;
    if (i >= 0) {
        int *pi = (int *)(b + i * 4 + (1896));
        int *pe = (int *)(b + ((lom_ix(i * 8) - 0) / 8 * 16 + 0) + (296));
        do {
            if ((char)pe[0] == 6) {
                char *s = f4d5ca0(lom_cld(8, &(pe[(2)])), *pi, &f.line, &f.col);
                if (s) {
                    strcpy(b + (3120), s);
                    *(int *)(b + (3580)) = f.line;
                    *(int *)(b + (3584)) = f.col;
                    break;
                }
            }
            i--;
            pe -= (4);
            pi--;
        } while (i >= 0);
    }
    lom_cst(8, &(*(int *)(b + (3592))),  (lom_cld(8, &(*(int *)(b + (256))))));
    lom_cst(8, &(*(int *)(b + (3600))),  (lom_cld(8, &(*(int *)(b + (264))))));
    *(int *)(b + (3588)) = *(int *)(b + (2296));
    strncpy(b + (3380), msg, 199);
    f.v = *(G9V2 *)(b + (3608));
    b[(3579)] = 0;
    *(int *)(b + (288)) = 1;
    if ((char)f.v.t == 6 && (f.v.t & 0x100) == 0) {
        *(int *)(b + (3608)) = 0;
        f4d05e0(f.v);
        *(unsigned *)(b + (3608)) = f.v.t;
        lom_cst(8, &(*(int *)(b + (3616))),  (f.v.p));
        return;
    }
    script_show_error();
}
