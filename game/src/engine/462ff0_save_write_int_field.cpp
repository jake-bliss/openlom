#include "../../include/lom/unit.h"
int __cdecl g3_539660(const void *p, int size, int n, void *fp);
struct G3CIntWr {
    int pad, v;
    int save_write_int_field(void *fp);
};
int G3CIntWr::save_write_int_field(void *fp)
{
    g3_539660(&v, 4, 1, fp);
    return 1;
}
