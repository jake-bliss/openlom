#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c4.h"
#ifdef __LP64__
struct L492 { long f492de0(int) __asm__("__ZN8G6ImpArr7f492de0Ei"); };
#else
typedef B492de0 L492;
#endif
#include "../../include/lom/lp64.h"
extern char g_572750[], g_572738[], g_572728[];
void __cdecl op_identifypage(GameScript *vm)
{
    ScriptValue v;
    char *s;
    int id;
    GameScript *g = vm;
    W4C4_POP_T(g, v);
    int e = g->error_code;
    g->error_code = 0;
    g->error_aux = 0;
    if (e != 0) {
        s = 0;
    } else if ((char)v.tag != 8) {
        g->throw_error(0xe);
        s = 0;
    } else {
        s = v.s;
    }
    if (s != 0) {
        W4C4_POP_T(g, v);
        unsigned t = v.tag & 0xff;
        if (t == 1) {
            id = v.i;
        } else if (t == 2) {
            id = v.i >> 8;
        } else if (t == 4) {
            id = (int)v.f;
        } else {
            g->raise_error(0xe);
            return;
        }
        int *pg = (int *)((B491ec0 *)imp_table)->graphic_get_page(id);
        if (pg == 0) {
            int **pp = (int **)((L492 *)imp_table)->f492de0(id);
            if (pp != 0) pg = *pp;
            if (pg == 0) {
                g->set_error_message(g_572750);
                return;
            }
        }
        if (lom_cld(8, &(pg[(14)])) != 0) {
            g->set_error_message(g_572738);
            return;
        }
        lom_cst(8, &(pg[(14)]),  ((long)script_dbg_alloc(strlen(s) + 1, script_dbg_file, 0x3fa, 0)));
        if (lom_cld(8, &(pg[(14)])) == 0) {
            g->set_error_message(g_572728);
            return;
        }
        strcpy((char *)lom_cld(8, &(pg[(14)])), s);
    }
}
