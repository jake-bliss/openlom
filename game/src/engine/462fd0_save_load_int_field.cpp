#include "../../include/lom/unit.h"
int __cdecl g3_5397f0(void *p, int size, int n, void *fp);
struct G3CIntRd {
    int pad, v;
    int save_load_int_field(void *fp);
};
int G3CIntRd::save_load_int_field(void *fp)
{
    g3_5397f0(&v, 4, 1, fp);
    return 1;
}
