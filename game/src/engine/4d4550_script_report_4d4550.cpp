#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
#pragma intrinsic(strcpy, strcat)
extern "C" char *__cdecl f4d4380(int) __asm__("__Z20sx_error_text_4d4380i");
extern "C" int __cdecl f53a090(char *, const char *, ...);
extern char g_5d5800[];
#ifdef __LP64__
extern "C" void lom_boot_mark(const char *);
#ifdef _WIN32
extern "C" int lom_err_code;
#endif
extern "C" void lom_script_trace(int);
extern "C" void lom_vmt_err(int, const char *);
extern "C" char *lom_sx_find_label(void *sx, int c, long v);
#endif
#ifdef __LP64__
void GameScript::script_report_4d4550()
{
    char buf[500];
    lom_script_trace(error_code);
    if (error_code == 0x16) {
        error_aux = 1;
        return;
    }
    cnt = cnt + 1;
    strcpy(buf, f4d4380(error_code));
    lom_vmt_err(error_code, buf);
    if (error_code == 0x11) {
        unsigned t = undef_name.tag;
        int pl = undef_name.i;
        strcpy(g_5d5800, "?");
        switch (t & 0xff) {
        case 0:
            strcpy(g_5d5800, "null");
            break;
        case 1:
            f53a090(g_5d5800, "%d", pl);
            break;
        case 2:
            f53a090(g_5d5800, "%g", (double)pl * 0.00390625);
            break;
        case 4:
            f53a090(g_5d5800, "%g", (double)undef_name.f);
            break;
        case 5: {
            NameRec *o = names[pl];
            if (t & 0x100)
                f53a090(g_5d5800, "/%s", o->name);
            else
                f53a090(g_5d5800, "%s", o->name);
            break;
        }
        case 6:
            strcpy(g_5d5800, (t & 0x100) ? "[ ... ]" : "{ ... }");
            break;
        case 7:
            strcpy(g_5d5800, "<< ... >>");
            break;
        case 8:
            f53a090(g_5d5800, "\"%s\"", undef_name.s);
            break;
        case 9: {
            char *s = lom_sx_find_label(this, t, LOM_SVQ(undef_name));
            strcpy(g_5d5800, s ? s : "???");
            break;
        }
        case 10:
            strcpy(g_5d5800, "[");
            break;
        case 11:
            strcpy(g_5d5800, "]");
            break;
        case 12:
            strcpy(g_5d5800, "{");
            break;
        case 13:
            strcpy(g_5d5800, "}");
            break;
        case 14:
            strcpy(g_5d5800, "<<");
            break;
        case 15:
            strcpy(g_5d5800, ">>");
            break;
        }
        strcat(buf, " : ");
        strcat(buf, g_5d5800);
    }
    lom_boot_mark(buf);
#ifdef _WIN32
    lom_err_code = error_code;
#endif
    f4d41c0(buf);
}
#else
struct GameScript {
    char p00[0x80];
    int **tab;
    char p84[0xc];
    int code;
    char p94[8];
    unsigned tag;
    int payload;
    int flag;
    char pa8[0xa78 - 0xa8];
    int cnt;
    char *f4d4310(unsigned, int);
    void f4d41c0(char *);
    void script_report_4d4550();
};
void GameScript::script_report_4d4550()
{
    int pl;
    char buf[500];
    if (code == 0x16) {
        flag = 1;
        return;
    }
    cnt = cnt + 1;
    strcpy(buf, f4d4380(code));
    if (code == 0x11) {
        pl = payload;
        unsigned t = tag;
        strcpy(g_5d5800, "?");
        switch (t & 0xff) {
        case 0:
            strcpy(g_5d5800, "null");
            break;
        case 1:
            f53a090(g_5d5800, "%d", pl);
            break;
        case 2:
            f53a090(g_5d5800, "%g", (double)pl * 0.00390625);
            break;
        case 4:
            f53a090(g_5d5800, "%g", (double)*(float *)&pl);
            break;
        case 5: {
            int *o = tab[pl];
            if (t & 0x100)
                f53a090(g_5d5800, "/%s", (char *)o[1]);
            else
                f53a090(g_5d5800, "%s", (char *)o[1]);
            break;
        }
        case 6:
            if (t & 0x100)
                strcpy(g_5d5800, "[ ... ]");
            else
                strcpy(g_5d5800, "{ ... }");
            break;
        case 7:
            strcpy(g_5d5800, "<< ... >>");
            break;
        case 8:
            f53a090(g_5d5800, "\"%s\"", pl);
            break;
        case 9: {
            char *s = f4d4310(t, pl);
            if (s)
                strcpy(g_5d5800, s);
            else
                strcpy(g_5d5800, "???");
            break;
        }
        case 10:
            strcpy(g_5d5800, "[");
            break;
        case 11:
            strcpy(g_5d5800, "]");
            break;
        case 12:
            strcpy(g_5d5800, "{");
            break;
        case 13:
            strcpy(g_5d5800, "}");
            break;
        case 14:
            strcpy(g_5d5800, "<<");
            break;
        case 15:
            strcpy(g_5d5800, ">>");
            break;
        }
        strcat(buf, " : ");
        strcat(buf, g_5d5800);
    }
#ifdef __LP64__
    lom_boot_mark(buf);
#endif
    f4d41c0(buf);
}
#endif
