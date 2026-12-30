#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
extern "C" int lom_clicks_fired(void);
#ifdef _WIN32
extern "C" void *lom_op_fn;
#endif
extern "C" int lom_vmt_on(void);
extern "C" void lom_vmt_pre(void *, const void *, int, int);
extern "C" void lom_vmt_post(const void *, int);
static void lom_optrace(void *op)
{
    Dl_info di;
    const char *nm = (dladdr(op, &di) && di.dli_sname) ? di.dli_sname : "?";
    static const char *ring[16];
    static int rn;
    ring[rn++ & 15] = nm;
    if (getenv("LOM_OPTRACE")[0] == '2') {
        if ((nm[0] == '_' && nm[1] == 'Z' && nm[2] == '1' && nm[3] == '4' && (LOM_UNSHIFTED("src/vm/4d3710_exec_native.cpp:19: []: object of unknown layout"), nm[7]) == 's' && (LOM_UNSHIFTED("src/vm/4d3710_exec_native.cpp:19: []: object of unknown layout"), nm[8]) == 'e' && (LOM_UNSHIFTED("src/vm/4d3710_exec_native.cpp:19: []: object of unknown layout"), nm[9]) == 't' && (LOM_UNSHIFTED("src/vm/4d3710_exec_native.cpp:19: []: object of unknown layout"), nm[10]) == 't')) {
            for (int i = 0; i < 16; i++)
                fprintf(stderr, "optrace: ring %s\n", ring[(rn + i) & 15]);
        }
        return;
    }
    fprintf(stderr, "optrace: %s\n", nm);
}
static void lom_svcheck(GameScript *vm, void *op)
{
    static unsigned long seen[512];
    static int nseen;
    int lim = vm->stack_limit;
    int sp = vm->sp;
    for (int i = sp; i < lim && i < sp + 8; i++) {
        unsigned t = vm->stack[i].tag & 0xff;
        if (t < 6 || t > 8)
            continue;
        unsigned long v = (unsigned long)vm->stack[i].p;
        unsigned long hi = v >> 32;
        if (v == 0 || (hi != 0 && hi != 0xfffffffful))
            continue;
        int dup = 0;
        for (int k = 0; k < nseen; k++)
            if (seen[k] == v)
                dup = 1;
        if (dup)
            continue;
        if (nseen < 512)
            seen[nseen++] = v;
        Dl_info di;
        const char *nm = (dladdr(op, &di) && di.dli_sname) ? di.dli_sname : "?";
        fprintf(stderr, "svcheck: %s left tag %u payload 0x%lx at stack[%d] sp %d\n", nm, t, v, i, sp);
    }
}
#endif
void GameScript::exec_native(unsigned tag, lom_svpay payload)
{
    int saved = trace_index;
    if (saved < 100) {
        lom_cst(8, &(trace[saved].tag),  (tag));
        LOM_SVW(trace[saved], payload);
        trace_aux[trace_index] = 0;
        trace_index++;
    }
#ifdef __LP64__
    int lom_vt = lom_vmt_on();
    if (lom_vt)
        lom_vmt_pre((void *)LOM_SVA(void (__cdecl *)(GameScript *), payload), &stack[sp], stack_limit - sp, saved);
#endif
#ifdef _WIN32
    void *lom_prev = lom_op_fn;
    lom_op_fn = (void *)LOM_SVA(void (__cdecl *)(GameScript *), payload);
#endif
    LOM_SVA(void (__cdecl *)(GameScript *), payload)(this);
#ifdef _WIN32
    lom_op_fn = lom_prev;
#endif
#ifdef __LP64__
    if (lom_vt)
        lom_vmt_post(&stack[sp], stack_limit - sp);
#endif
#ifdef __LP64__
    static int svcheck_on = -1;
    if (svcheck_on < 0)
        svcheck_on = getenv("LOM_SVCHECK") != 0;
    static int optrace_on = -1;
    if (optrace_on < 0)
        optrace_on = getenv("LOM_OPTRACE") != 0;
    if (optrace_on && (lom_clicks_fired() || getenv("LOM_OPTRACE")[0] == '2'))
        lom_optrace((void *)LOM_SVA(void (__cdecl *)(GameScript *), payload));
    if (svcheck_on)
        lom_svcheck(this, (void *)LOM_SVA(void (__cdecl *)(GameScript *), payload));
#endif
    trace_index = saved;
}
