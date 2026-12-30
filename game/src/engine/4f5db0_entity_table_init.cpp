#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) Elem58 {
    char b[0x58];
    Elem58() __asm__("__ZN5K8ClsC1Ev");
    ~Elem58() __asm__("__ZN2C8D1Ev");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
char lom_gap_0[72]; };
struct Pool58 : EntityTable {
    void post() __asm__("__ZN7T4f5d2018entity_table_resetEv");
    int entity_table_init(int n, int m, long x);
};
int Pool58::entity_table_init(int n, int m, long x)
{
    int i;
    clear();
    slots = (Entity **)eng_dbg_alloc(n * 8, eng_dbg_file, 0x3fa, 0);
    if (slots == 0)
        goto fail;
    sorted = (Entity **)eng_dbg_alloc(n * (8 + 0 * (int)sizeof(char)), eng_dbg_file, 0x3fa, 0);
    if (sorted == 0)
        goto fail;
    if (m > 0) {
        aux = (AuxBase *)new Elem58[m];
        if (aux == 0)
            goto fail;
    } else
        aux = 0;
    lom_cst(8, &(first_dynamic),  (m));
    lom_cst(8, (int *)&(p20),  (x));
    lom_cst(8, &(cap),  (n));
    lom_cst(8, &(max_used),  (0));
    for (i = 0; i < n; i++) {
        ((long *)slots)[i] = 0;
        ((long *)sorted)[i] = 0;
    }
    post();
    return 1;
fail:
    return 0;
}
