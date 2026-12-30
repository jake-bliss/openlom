#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/surfaces.h"
#include "../../include/lom/direct.h"
extern "C" char *__cdecl strcpy(char *, const char *);
#pragma intrinsic(strcpy)
extern "C" void *f539610(const char *name, const char *mode);
extern char script_dbg_name_buf[];
struct D4Sd {
    char p0[0x88];
    char lom_gap_0[104]; int f88;
    char q[0x764 - 0x8c];
    char lom_gap_1[824]; char path[0x104];
    void *fp;
    char *script_dbg_find_4d5ca0(int *a, int idx, int *o1, int *o2);
};
char *D4Sd::script_dbg_find_4d5ca0(int *a, int idx, int *o1, int *o2)
{
    char name[0x104];
    unsigned rec;
    int id;
    int vals[2];
    if (f88 == 0) {
        *o1 = 0;
        *o2 = 0;
        return 0;
    }
    int reopen = 0;
    if (fp != 0) {
        eng_free(fp);
        fp = 0;
        reopen = 1;
    }
    void *f = f539610(path, "rb");
    if (f == 0) {
        if (reopen) fp = f539610(path, "ab");
        return 0;
    }
    {
        script_dbg_name_buf[0] = 0;
        int cnt = ((ScriptArray *)a)->count;
        unsigned r = eng_fread(&rec, 1, 1, f);
        while (r == 1) {
            switch (rec & 0xff) {
            case 0:
                r = eng_fread(name, 0x104, 1, f);
                if (r != 1) goto done;
                *o1 = 0;
                strcpy(script_dbg_name_buf, name);
                *o2 = 0;
                cnt = ((ScriptArray *)a)->count;
                break;
            case 1:
                r = eng_fread(&id, 4, 1, f);
                if (r != 1) goto done;
                cnt = ((ScriptArray *)a)->count;
                if (id == (int)a) {
                    strcpy(script_dbg_name_buf, name);
                    eng_free(f);
                    if (reopen) fp = f539610(path, "ab");
                    return script_dbg_name_buf;
                }
                break;
            case 2:
                r = eng_fread(vals, 8, 1, f);
                if (r != 1) goto done;
                cnt = cnt - 1;
                if (cnt == idx) {
                    *o1 = vals[0];
                    *o2 = vals[1];
                }
                break;
            default:
                OutputDebugStringA("Unknown record_type in script debug data file\r\n");
                goto done;
            }
            r = eng_fread(&rec, 1, 1, f);
        }
done:
        eng_free(f);
    }
    if (reopen) fp = f539610(path, "ab");
    return 0;
}
