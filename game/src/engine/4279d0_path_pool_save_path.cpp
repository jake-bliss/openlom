#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Buf {
    char *data;
    int size;
    int path_pool_save_path(int a, void *fp);
};
int Buf::path_pool_save_path(int a, void *fp)
{
    int i, cnt = 0;
    if (a >= 0)
        for (i = a; i < size; i++) {
            cnt++;
            if (data[i] & 8)
                break;
        }
    eng_fwrite(&cnt, 4, 1, fp);
    if (cnt > 0)
        eng_fwrite(data + a, 1, cnt, fp);
    return 1;
}
