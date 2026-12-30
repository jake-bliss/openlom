#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" __declspec(dllimport) void *__stdcall GlobalAlloc(unsigned, unsigned long);
extern "C" __declspec(dllimport) void *__stdcall GlobalLock(void *);
extern "C" __declspec(dllimport) void *__stdcall GlobalHandle(const void *);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void *);
extern "C" __declspec(dllimport) void *__stdcall GlobalFree(void *);
#include "../../include/lom/direct.h"
struct D1DpLobby {
    virtual int __stdcall v0();
    virtual int __stdcall v1();
    virtual int __stdcall rel();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall v5();
    virtual int __stdcall v6();
    virtual int __stdcall v7();
    virtual int __stdcall conn(int app, void *data, unsigned long *size);
};
extern int __stdcall d1_533846(int a, D1DpLobby **out, int b, int c, int d);
extern char *lobby_connection_string;
int __cdecl dp_conn_name_477dd0(char **out)
{
    D1DpLobby *lb;
    unsigned long size;
    int ok = 1;
    if (lobby_connection_string != 0)
        eng_dbg_free(lobby_connection_string, eng_dbg_file, 0x3eb, 0);
    if (d1_533846(0, &lb, 0, 0, 0) < 0)
        return 0;
    if (lb->conn(0, 0, &size) != (int)0x8877001e) {
        lb->rel();
        return 0;
    }
    void *h = GlobalAlloc(0x42, size);
    char *mem = (char *)GlobalLock(h);
    if (mem == 0) {
        lb->rel();
        return 0;
    }
    if (lb->conn(0, mem, &size) < 0)
        ok = 0;
    if (ok != 0) {
        char *s = *(char **)(*(char **)(mem + 8) + (80));
        if (s != 0) {
            unsigned n = strlen(s) + 1;
            lobby_connection_string = (char *)eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0);
            strcpy(lobby_connection_string, *(char **)(*(char **)(mem + 8) + (80)));
            *out = lobby_connection_string;
        }
    }
    lb->rel();
    GlobalUnlock(GlobalHandle(mem));
    GlobalFree(GlobalHandle(mem));
    return ok;
}
