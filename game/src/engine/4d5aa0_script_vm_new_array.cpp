#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain_script.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/sx_view.h"
struct G9Arr {
    lom_iptr items;
    int count;
    int u8;
    int uc;
};
G9Val *G9Sx::script_vm_new_array(G9Val *out, int n)
{
    G9Val u;
    u.t = 0;
    G9Arr *a = (G9Arr *)f4d3110((int)sizeof(G9Arr));
    if (!a) {
        *out = u;
        return out;
    }
    ((SxView *)this)->array_bytes += (int)sizeof(G9Arr);
    a->count = n;
    a->u8 = 0;
    a->uc = 0;
    if (n > 0) {
        G9Val *e = (G9Val *)f4d3110(n * (int)sizeof(G9Val));
        a->items = (lom_iptr)e;
        if (!e) {
            *out = u;
            return out;
        }
        ((SxView *)this)->array_bytes += n * (int)sizeof(G9Val);
    } else {
        a->items = 0;
    }
    int i = 0;
    if (i < n) {
        do {
            G9Val *base = (G9Val *)a->items;
            i++;
            base[i - 1] = u;
        } while (i < n);
    }
    G9Val r = {6, (lom_iptr)a};
    *out = r;
    return out;
}
#else
G9Val *G9Sx::script_vm_new_array(G9Val *out, int n)
{
    G9Val u;
    u.t = 0;
    int *a = (int *)f4d3110(16);
    if (!a) {
        *out = u;
        return out;
    }
    *(int *)((char *)this + 0xa84) += 16;
    a[1] = n;
    a[2] = 0;
    a[3] = 0;
    if (n > 0) {
        int *e = (int *)f4d3110(n * 8);
        *a = (int)e;
        if (!e) {
            *out = u;
            return out;
        }
        *(int *)((char *)this + 0xa84) += n * 8;
    } else {
        *a = 0;
    }
    int i = 0;
    if (i < n) {
        do {
            int *base = (int *)*a;
            i++;
            ((G9Val *)base)[i - 1] = u;
        } while (i < n);
    }
    G9Val r = {6, (int)a};
    *out = r;
    return out;
}
#endif
