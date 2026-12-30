#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
void G9Sx::script_dump_error_call_stack(const char *path)
{
    char buf[500];
    int line, col;
    void *fp = f539610(path, "ab");
    f53a090(buf, "-- last error call stack --\r\n");
    if (fp)
        f53b3e0(buf, fp);
    OutputDebugStringA(buf);
    int i = *(int *)((char *)this + (2296)) - 1;
    if (i >= 0) {
        int *pi = (int *)((char *)this + i * 4 + (1896));
        int *pe = (int *)((char *)this + ((lom_ix(i * 8) - 0) / 8 * 16 + 0) + (296));
        do {
            int k = pe[0];
            lom_iptr b = lom_cld(8, &(pe[(2)]));
            if ((char)k == 6) {
                char *s = f4d5ca0(b, *pi, &line, &col);
                if (!s)
                    f53a090(buf, "%d. ?\r\n", i);
                else
                    f53a090(buf, "%d. %s, Line %d,Column %d\r\n", i, s, line, col);
                if (fp)
                    f53b3e0(buf, fp);
                OutputDebugStringA(buf);
            }
            i--;
            pe -= (4);
            pi--;
        } while (i >= 0);
    }
    f53a090(buf, "---------------------------\r\n");
    OutputDebugStringA(buf);
    if (fp)
        f5394d0(fp);
}
