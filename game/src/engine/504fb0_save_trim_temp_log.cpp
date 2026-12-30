#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/views.h"
#ifdef __LP64__
extern "C" int feof(void *);
extern "C" int ferror(void *);
#define AT_END(f) (feof((void *)(f)) || ferror((void *)(f)))
#else
#define AT_END(f) ((f)->flag & 0x30)
#endif
void E4Rs::save_trim_temp_log(int a, int keep)
{
    char buf[1000];
    char *path = f505110(a, -1);
    int n = 0;
    E4File *tmp = f53bad0();
    if (tmp) {
        E4File *f = f539610(path, str_fopen_rb);
        if (f) {
            do {
                if (f53b350(buf, 1000, f)) {
                    f539580(tmp, str_format_s, buf);
                    n++;
                }
            } while (!AT_END(f));
            f5394d0(f);
        }
        if (n > keep) {
            f53a790(path);
            E4File *o = f539610(path, str_mode_wb);
            if (o) {
                int skip = n - keep;
                int i = 0;
                f53a140(tmp, i, i);
                do {
                    if (i >= n)
                        break;
                    if (f53b350(buf, 1000, tmp) && i >= skip)
                        f539580(o, str_format_s, buf);
                    i++;
                } while (!AT_END(tmp));
                f5394d0(o);
            }
        }
        f5394d0(tmp);
    }
}
