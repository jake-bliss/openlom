#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int __cdecl f5394d0(void *f);
struct G10Pu {
    char *f4fe5b0(char *tail) __asm__("__ZN5G10Pt18file_build_cd_pathEPKc");
    char *file_find_local_or_cd(char *name);
};
char *G10Pu::file_find_local_or_cd(char *name)
{
    void *f = f539610(name, str_fopen_rb);
    if (f) {
        f5394d0(f);
        return name;
    }
    char *p = f4fe5b0(name);
    if (p) {
        void *f2 = f539610(p, str_fopen_rb);
        if (f2) {
            f5394d0(f2);
            return p;
        }
    }
    return 0;
}
