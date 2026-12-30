#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
extern "C" int __cdecl strlen(const char *);
#pragma intrinsic(strcpy, strcat, strlen)
extern char str_backslash[];
#ifdef __LP64__
#define E3FA long
#else
#define E3FA int
#endif
struct E3Dir {
    char p000[0x110];
    char lom_gap_0[48]; char *dir;
    int file_open_in_dir_4feb10(const char *name, E3FA flags);
};
int E3Dir::file_open_in_dir_4feb10(const char *name, E3FA flags)
{
    if (f5338ee(name, 1, 0, flags) != 0 || !dir)
        return 1;
    char buf[260];
    strcpy(buf, dir);
    if (buf[strlen(buf) - 1] != '\\')
        strcat(buf, str_backslash);
    strcat(buf, name);
    return f5338ee(buf, 1, 0, flags) != 0;
}
