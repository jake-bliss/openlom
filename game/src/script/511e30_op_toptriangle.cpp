#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c6.h"
#include "../../include/lom/direct.h"
struct __attribute__((aligned(8))) W4c6TtL { W4c6Bm bm; int pts[17]; int out[14]; };
void __cdecl op_toptriangle(GameScript *vm)
{
    GameScript *g = vm;
    struct W4c6TtM { ScriptValue v; void *lb4; unsigned lb0; int lac; } M;
    ScriptValue &v = M.v;
    unsigned &lb0 = M.lb0;
    void *&lb4 = M.lb4;
    W4c6TtL L;
    int *pts = L.pts;
    int &lac = M.lac;
    {
        ((W4c6Pop *)g)->f40adb0(&v);
        if (!script_value_decode(&v, &pts[2], (int *)&lb0, (float *)&lb4)) goto thr;
    }
    if (!g->pop_int(&pts[8])) return;
    if (!g->pop_int(&pts[7])) return;
    {
        ((W4c6Pop *)g)->f40adb0(&v);
        if (!script_value_decode(&v, &pts[1], (int *)&lb0, (float *)&lb4)) goto thr;
    }
    if (!g->pop_int(&pts[6])) return;
    {
        ((W4c6Pop *)g)->f40adb0(&v);
        if (!script_value_decode(&v, &pts[5], (int *)&lb0, (float *)&lb4)) { g->raise_error(0xe); return; }
    }
    {
        ((W4c6Pop *)g)->f40adb0(&v);
        if (!script_value_decode(&v, &pts[0], (int *)&lb0, (float *)&lb4)) goto thr;
    }
    {
        ((W4c6Pop *)g)->f40adb0(&v);
        if (!script_value_decode(&v, &pts[4], (int *)&lb0, (float *)&lb4)) { g->raise_error(0xe); return; }
    }
    {
        ((W4c6Pop *)g)->f40adb0(&v);
        if (!script_value_decode(&v, &pts[3], (int *)&lb0, (float *)&lb4)) { g->raise_error(0xe); return; }
    }
    {
        ((W4c6Pop *)g)->f40adb0(&v);
        if (!script_value_decode(&v, &lac, (int *)&lb0, (float *)&lb4)) goto thr;
    }
    {
        if (g->sp < g->stack_limit) {
            ScriptValue *s = g->stack;
            int n = g->sp + 1;
            g->sp = n;
            v = s[n - 1];
        } else {
            g->raise_error(6);
            lom_cst(8, &(v.tag),  (0));
        }
        if (!script_value_decode(&v, &pts[15], (int *)&lb0, (float *)&lb4)) { g->raise_error(0xe); return; }
    }
    {
        int err = g->error_code;
        g->error_code = 0;
        g->error_aux = 0;
        if (err != 0) return;
    }
    {
        int *o = (int *)((W4c6Ob *)imp_table)->graphic_get_doodad(lac);
        if (o == 0) {
            g->set_error_message(g_573b54);
            return;
        }
        lb4 = ((W4c6Ps *)&g_584ae8)->display_lock_back_buffer();
        if (lb4 != 0) {
            L.bm.f495db0(o, 0, 0);
            lb0 = GetTickCount();
            pts[9] = 0;
            pts[10] = 0;
            pts[11] = 0x1ff0000;
            pts[12] = 0;
            pts[13] = 0;
            pts[14] = 0x3ff0000;
            {
                int *p6 = pts;
                int k = 3;
                int *p3 = pts + 4;
                do {
                    p3[-1] <<= 16;
                    *p3 <<= 16;
                    *p6 <<= 16;
                    p6++;
                    k--;
                    p3 += 2;
                } while (k != 0);
            }
            {
                int *p6 = pts;
                int *p4 = L.out;
                int i = 0;
                int j;
                do {
                    j = i + 8;
                    p4[-1] = *(int *)((char *)pts + i + 0xc);
                    p4[0] = *(int *)((char *)pts + i + 0x10);
                    p4[1] = *(int *)((char *)pts + i + 0x24);
                    p4[2] = *(int *)((char *)pts + i + 0x28);
                    p4[3] = *p6;
                    p6++;
                    p4 += 5;
                    i = j;
                } while (j < 0x18);
            }
            unsigned long t = GetTickCount();
            if (g->sp == 0) {
                g->throw_error(3);
            } else {
                ScriptValue pv;
                pv.tag = 1;
                pv.i = (int)(t - lb0);
                int n = g->sp - 1;
                g->sp = n;
                g->stack[n] = pv;
            }
            ((W4c6Ps2 *)&g_584ae8)->display_unlock_back_buffer(lb4);
            ((W4c6Ps2 *)&g_584ae8)->display_present_back_buffer();
        }
        return;
    }
thr:
    g->throw_error(0xe);
}
