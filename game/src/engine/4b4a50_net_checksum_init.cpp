#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void *, char *, unsigned long);
#include "../../include/lom/direct.h"
void __fastcall net_checksum_init(int *s)
{
    char name[260];
    int *p = (int *)((char *)s + (24));
    int n;
    for (n = 6; n != 0; n--)
        *p++ = 1;
    n = 100;
    p = (int *)((char *)s + (212));
    do {
        p[-0x29] = 0;
        p[6] = 0;
        n--;
        int *q = p;
        int k;
        for (k = 6; k != 0; k--)
            *q++ = 0;
        p += 0x30;
    } while (n != 0);
    g_584aa0 = 0;
    g_584aa4 = 1;
    g_584ae4 = 0;
    GetModuleFileNameA(0, name, 0x104);
    void *fp = f539610(name, str_fopen_rb);
    if (fp != 0) {
        unsigned len = f548e10(f548ec0(fp));
        char *buf;
        eng_fread(buf = (char *)eng_dbg_alloc(len, eng_dbg_file, 0x3fa, 0), 1, len, fp);
        unsigned i = 0;
        exe_checksum = 0;
        if (i < len) {
            do {
                exe_checksum += (unsigned char)buf[i];
                i++;
            } while (i < len);
        }
        if (buf != 0)
            eng_dbg_free(buf, eng_dbg_file, 0x3f6, 0);
        eng_free(fp);
    }
}
