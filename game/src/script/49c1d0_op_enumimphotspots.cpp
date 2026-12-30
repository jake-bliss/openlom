#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
#include "../../include/lom/g6tb.h"
#include "../../include/lom/g6cell.h"
#endif
void __cdecl op_enumimphotspots(GameScript *vm)
{
    GameScript *g = vm;
    struct Fr {
        int id;
        int pad[6];
        ScriptValue v;
        int i; int  pad2;
        ScriptValue cb;
    } f;
    f.cb = g->pop();
    if ((char)f.cb.tag == 0)
        return;
    if (!g->pop_int(&f.id))
        return;
    int *p = (int *)((B492850 *)imp_table)->graphic_get_imp(f.id);
    if (p == 0) {
        g->set_error_message(g_55c898);
        return;
    }
#ifdef __LP64__
    G6ImpEnt *ent = *(G6ImpEnt **)p;
    if (ent == 0)
        return;
    G6Tb *tb = (G6Tb *)ent->raw;
    int n1 = tb == 0 ? 0 : tb->cnt;
#else
    if (*p == 0)
        return;
#define W4C3EH_A (*(W4c3EhA **)p)
    int n1 = W4C3EH_A->b == 0 ? 0 : W4C3EH_A->b->n;
#endif
    for (int x = 0; x < n1; x++) {
#ifdef __LP64__
        int n2 = tb->recs[x & 0xffff].n;
#else
        unsigned xo = (x & 0xffff) << 4;
        int n2 = *(unsigned char *)(W4C3EH_A->b->tab + xo + 0xb);
#endif
        for (int y = 0; y < n2; y++) {
#ifdef __LP64__
            int n3 = tb->recs[x & 0xffff].subs[y & 0xffff].m;
#else
            int yo = (y & 0xffff) * 8;
            int n3 = *(unsigned short *)(*(char **)(W4C3EH_A->b->tab + 0xc + xo) + 2 + yo);
#endif
            for (int z = 0; z < n3; z++) {
#ifdef __LP64__
                G6Fr *rec = (G6Fr *)tb->recs[x & 0xffff].subs[y & 0xffff].cells + (z & 0xffff);
                if (rec == 0)
                    continue;
                int n = rec->n;
#else
                char *rec = *(char **)(*(char **)(W4C3EH_A->b->tab + 0xc + xo) + 4 + yo) + (z & 0xffff) * 0x10;
                if (rec == 0)
                    continue;
                int n = *(unsigned short *)rec >> 8;
#endif
                for (int k = 1; k < n; k++) {
#ifdef __LP64__
                    char *e = (char *)(rec->ents + k);
#else
                    char *e = *(char **)(rec + 8) + k * 6;
#endif
                    unsigned short u = *(unsigned short *)e;
                    int w = *(int *)(e + 2);
                    do { if ((g)->sp != 0) { ScriptValue *s_ = (g)->stack; int n_ = (g)->sp - 1; (g)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((x))); } else { (g)->raise_error(3); } } while (0);
                    do { if ((g)->sp != 0) { ScriptValue *s_ = (g)->stack; int n_ = (g)->sp - 1; (g)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((y))); } else { (g)->raise_error(3); } } while (0);
                    do { if ((g)->sp != 0) { ScriptValue *s_ = (g)->stack; int n_ = (g)->sp - 1; (g)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((z))); } else { (g)->raise_error(3); } } while (0);
                    do { if ((g)->sp != 0) { ScriptValue *s_ = (g)->stack; int n_ = (g)->sp - 1; (g)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((u))); } else { (g)->raise_error(3); } } while (0);
                    do { if ((g)->sp != 0) { ScriptValue *s_ = (g)->stack; int n_ = (g)->sp - 1; (g)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  (((short)w))); } else { (g)->raise_error(3); } } while (0);
                    g->push(1, LOM_SVN((short)(w >> 16)));
                    g->exec_value(f.cb.tag, LOM_SVV(f.cb));
                    int t = g->exit_flag;
                    g->exit_flag = g->quit_flag;
                    if (t != 0)
                        return;
                }
            }
        }
    }
}
