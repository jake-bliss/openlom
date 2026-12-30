#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g7mapcall.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
extern char str_mode_wb[];
#ifdef __LP64__
void *__cdecl f539610(char *, char *);
#else
void *__cdecl f539610(int, char *);
#endif
struct T4a5400 : G7MapCall {
    int map_save_file(lom_iptr x);
};
int T4a5400::map_save_file(lom_iptr x)
{
#ifdef __LP64__
    void *p = f539610(LOM_I2P(char *, x), str_mode_wb);
#else
    void *p = f539610(x, str_mode_wb);
#endif
    map_write_cells(p);
    eng_free(p);
    return 1;
}
