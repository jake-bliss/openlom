#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
struct G10Op {
    char *f4fe5b0(char *n) __asm__("__ZN5G10Pt18file_build_cd_pathEPKc");
#ifdef __LP64__
    void *file_open_local_or_cd(char *n);
#else
    void file_open_local_or_cd(char *n);
#endif
};
#ifdef __LP64__
void *G10Op::file_open_local_or_cd(char *n)
{
    void *f = f539610(n, str_fopen_rb);
    if (f == 0) {
        char *p = f4fe5b0(n);
        if (p == 0)
            return 0;
        return f539610(p, str_fopen_rb);
    }
    return f;
}
#else
void G10Op::file_open_local_or_cd(char *n)
{
    if (f539610(n, str_fopen_rb) == 0) {
        char *p = f4fe5b0(n);
        if (p == 0)
            return;
        f539610(p, str_fopen_rb);
    }
}
#endif
