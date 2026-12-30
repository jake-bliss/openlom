#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d_p3.h"
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
#include "../../include/lom/g6tb.h"
#include "../../include/lom/g6cell.h"
#endif
struct HsE_d3 { int p0; char *p4; };
struct HsT_d3 { char p[12]; HsE_d3 *p12; };
struct HsB_d3 { char p[0x1c]; HsT_d3 *tab; };
struct HsA_d3 { char p[8]; HsB_d3 *b; };
void __cdecl op_getimphotspot(GameScript *vm)
{
    int a, b, c, d, e;
    {
        ScriptValue v = vm->pop();
        int i;
        float f;
        if (!script_value_decode(&v, &a, &i, &f)) goto bad;
    }
    {
        ScriptValue v = vm->pop();
        int i;
        float f;
        if (!script_value_decode(&v, &b, &i, &f)) goto bad;
    }
    {
        ScriptValue v = vm->pop();
        int i;
        float f;
        if (!script_value_decode(&v, &c, &i, &f)) goto bad;
    }
    {
        ScriptValue v = vm->pop();
        int i;
        float f;
        if (!script_value_decode(&v, &d, &i, &f)) goto bad;
    }
    {
        ScriptValue v = vm->pop();
        int i;
        float f;
        if (!script_value_decode(&v, &e, &i, &f)) goto bad;
    }
    {
        char **o = (char **)((B492850 *)imp_table)->graphic_get_imp(e);
        if (o == 0) {
            vm->set_error_message(g_55c87c);
            { ScriptValue r_; r_.tag = 1; r_.i = 0; vm->push_value(r_); }
            return;
        }
#ifdef __LP64__
        unsigned x = d & 0xffff;
        unsigned y = b & 0xffff;
        unsigned z = c & 0xffff;
        G6Tb *tb = (G6Tb *)((G6ImpEnt *)*o)->raw;
        G6Fr *fr = (G6Fr *)tb->recs[x].subs[z].cells + y;
        if (fr == 0) {
            vm->set_error_message(g_55c860);
            { ScriptValue r_; r_.tag = 1; r_.i = 0; vm->push_value(r_); }
            return;
        }
        short *hit = 0;
        for (int k = 1; k < fr->n; k++) {
            if ((unsigned short)(short)a == fr->ents[k].key) {
                hit = &fr->ents[k].x;
                break;
            }
        }
#else
        HsA_d3 *A = *(HsA_d3 **)o;
        unsigned x = d & 0xffff;
        unsigned y = b & 0xffff;
        HsT_d3 *t = A->b->tab;
        unsigned z = c & 0xffff;
        char *rec = t[x].p12[z].p4 + (y << 4);
        if (rec == 0) {
            vm->set_error_message(g_55c860);
            { ScriptValue r_; r_.tag = 1; r_.i = 0; vm->push_value(r_); }
            return;
        }
        int n = (*(unsigned short *)rec) >> 8;
        short *hit = 0;
        int k = 1;
        if (n > k) {
            char *ents = *(char **)(rec + 8);
            short key = (short)a;
            char *p = ents + 6;
            for (; k < n; k++, p += 6) {
                if (key == *(short *)p) {
                    hit = (short *)(ents + k * 6 + 2);
                    break;
                }
            }
        }
#endif
        if (hit == 0) {
            vm->set_error_message(g_55c840);
            { ScriptValue r_; r_.tag = 1; r_.i = 0; vm->push_value(r_); }
            return;
        }
        { ScriptValue r_; r_.tag = 1; r_.i = hit[0]; vm->push_value(r_); }
        { ScriptValue r_; r_.tag = 1; r_.i = hit[1]; vm->push_value(r_); }
        { ScriptValue r_; r_.tag = 1; r_.i = 1; vm->push_value(r_); }
        return;
    }
bad:
    vm->throw_error(0xe);
}
