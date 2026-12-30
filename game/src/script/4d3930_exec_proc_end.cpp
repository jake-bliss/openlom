#include <stdio.h>
extern "C" size_t lom_crt_fwrite(const void *, size_t, size_t, FILE *);
#define fwrite lom_crt_fwrite
#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/lp64.h"
#include <stdio.h>
void GameScript::exec_proc_end(unsigned tag, lom_svpay payload)
{
    ScriptArray *ap = 0;
    int idx = sp;
    int lim = stack_limit;
    int j = idx;
    if (idx < lim) {
        char *q = (char *)stack + idx * LOM_SZ(8, (int)sizeof(ScriptValue));
        do {
            if (*q == 12)
                break;
            j++;
            q += LOM_SZ(8, (int)sizeof(ScriptValue));
        } while (j < lim);
    }
    if (j == lim) {
        error_code = 0xb;
        goto fail;
    }
    {
        int n = j - idx;
        int t = 0;
        ScriptArray *arr = (ScriptArray *)alloc((int)sizeof(ScriptArray));
        if (arr) {
            array_bytes += LOM_SZ(0x10, (int)sizeof(ScriptArray));
            arr->count = n;
            arr->unk_08 = 0;
            arr->unk_0c = 0;
            if (n > 0) {
                arr->items = (ScriptValue *)alloc(n * (int)sizeof(ScriptValue));
                if (arr->items == 0)
                    goto built;
                array_bytes += n * LOM_SZ(8, (int)sizeof(ScriptValue));
            } else {
                arr->items = 0;
            }
            for (int k = 0; k < n; k++) {
                lom_cst(8, &(arr->items[k].tag),  (t));
                arr->items[k].p = ap;
            }
            t = 6;
            ap = arr;
        }
    built:
        ScriptValue r;
        r.tag = t;
        r.p = ap;
        if (t == 0) {
            error_code = 2;
            goto fail;
        }
        for (int off = n * LOM_SZ(8, (int)sizeof(ScriptValue)); n > 0; n--) {
            unsigned vt;
            void *vp;
            if (sp < stack_limit) {
                ScriptValue *s = stack;
                int m = sp + 1;
                sp = m;
                vt = lom_cld(8, &(s[m - 1].tag));
                vp = s[m - 1].p;
            } else {
                error_code = 6;
                report();
                vt = 0;
                error_code = 0;
                error_aux = 0;
                vp = ap;
            }
            off -= LOM_SZ(8, (int)sizeof(ScriptValue));
            char *base = (char *)ap->items;
            lom_cst(8, &(*(unsigned *)(base + off)),  (vt));
            *(void **)(base + off + LOM_SZ(4, (int)__builtin_offsetof(ScriptValue, p))) = vp;
            ScriptValue *pos = (ScriptValue *)f870 + sp - 1;
            int lg[2] = {(int)pos->tag, pos->i};
            if (file_868) {
                char c = 2;
                fwrite(&c, 1, 1, (FILE *)file_868);
                fwrite(lg, 8, 1, (FILE *)file_868);
            }
        }
        if (file_868) {
            char c = 1;
            fwrite(&c, 1, 1, (FILE *)file_868);
            fwrite(&ap, 4, 1, (FILE *)file_868);
        }
        if (sp < stack_limit) {
            sp++;
        } else {
            error_code = 6;
            report();
            error_code = 0;
            error_aux = 0;
        }
        if (sp != 0) {
            ScriptValue *s = stack;
            int m = sp - 1;
            sp = m;
            lom_cst(8, &(s[m].tag),  (6));
            s[m].p = r.p;
            return;
        }
        error_code = 3;
    }
fail:
    report();
    error_code = 0;
    error_aux = 0;
}
