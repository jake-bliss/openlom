#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
#include "../../include/lom/lp64.h"
#define D5PUSHV(vm, T, X) \
    do { \
        ScriptValue v_; \
        v_.tag = (T); \
        v_.i = (X); \
        if ((vm)->sp != 0) { \
            ScriptValue *s_ = (vm)->stack; \
            int n_ = (vm)->sp - 1; \
            (vm)->sp = n_; \
            s_[n_] = v_; \
        } else { \
            (vm)->throw_error(3); \
        } \
    } while (0)
extern int __cdecl f4a2380(const char *name, unsigned char *out) __asm__("__Z20gfx_load_lbm_palettePKcl");
extern int __cdecl f4026a0(ScriptValue *, int *, int *, float *) __asm__("__Z19script_value_decodePK11ScriptValuePiS2_Pf");
extern char g_5aea70[];
extern int pixel_red_shift;
extern unsigned char g_5853f0;
extern int pixel_green_shift;
extern unsigned char g_5853f8;
extern int pixel_blue_shift;
extern unsigned char g_585400;
struct D5Pl {
    void pal_calc_light_tables_from_script(GameScript *vm, unsigned tag, lom_svpay payload);
};
void D5Pl::pal_calc_light_tables_from_script(GameScript *vm, unsigned tag, lom_svpay payload)
{
    short *dest = (short *)this;
    int row;
    int idx;
    int a, b, c;
    float xb;
    int fb;
    float xa;
    ScriptValue v1;
    float xc;
    ScriptValue v2;
    int fc;
    ScriptValue v3;
    int fa;
    unsigned char pal[768];
    int col;
    unsigned char *p;
    f4a2380(g_5aea70, pal);
    idx = 0x152;
    for (row = 0; row < 0x100; row++) {
        p = pal + 1;
        for (col = 0; col < 0x100; col++) {
            a = p[-1] << 2;
            b = p[0] << 2;
            c = p[1] << 2;
            D5PUSHV(vm, 1, a);
            D5PUSHV(vm, 1, b);
            D5PUSHV(vm, 1, c);
            D5PUSHV(vm, 1, row);
            vm->exec_value(tag, payload);
            v1 = vm->pop();
            if (f4026a0(&v1, &c, &fc, &xc) == 0)
                goto bad;
            v2 = vm->pop();
            if (f4026a0(&v2, &b, &fb, &xb) == 0)
                goto bad;
            v3 = vm->pop();
            if (f4026a0(&v3, &a, &fa, &xa) == 0)
                goto bad;
            if (a < 1)
                a = 0;
            if (a > 0xff)
                a = 0xff;
            if (b < 1)
                b = 0;
            if (b > 0xff)
                b = 0xff;
            if (c < 1)
                c = 0;
            if (c > 0xff)
                c = 0xff;
            p += 3;
            dest[idx + col] = (short)(((a >> g_5853f0) << pixel_red_shift) + ((c >> g_585400) << pixel_blue_shift) + ((b >> g_5853f8) << pixel_green_shift));
        }
        idx += 0x100;
    }
    return;
bad:
    vm->error_code = 0xe;
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
}
