#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g7e30.h"
#include "../../include/lom/lp64.h"
struct T4af280 : G7E30 {
    int f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24, f28, f2c, f30;
    void missile_type_release_imps();
};
#ifdef __LP64__
struct Mis4af280 {
    int t1; lom_iptr v1; int t2; lom_iptr v2; int t3; lom_iptr v3;
    int f18, res[3], stamp[3];
};
void T4af280::missile_type_release_imps()
{
    Mis4af280 *r = (Mis4af280 *)this;
    f4b0dc0(&r->res[0], &r->stamp[0]);
    f4b0dc0(&r->res[1], &r->stamp[1]);
    f4b0dc0(&r->res[2], &r->stamp[2]);
}
#else
void T4af280::missile_type_release_imps()
{
    f4b0dc0(&f1c, &f28);
    f4b0dc0(&f20, &f2c);
    f4b0dc0(&f24, &f30);
}
#endif
