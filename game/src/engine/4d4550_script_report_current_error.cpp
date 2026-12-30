#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
#pragma intrinsic(strcpy, strcat)
extern "C" char *__cdecl f4d4380(int) __asm__("__Z22script_error_code_texti");
extern "C" int __cdecl f53a090(char *, const char *, ...);
extern char script_print_buf[];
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
void GameScript::script_report_current_error()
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
        strcpy(script_print_buf, "?");
        switch (t & 0xff) {
        case 0:
            strcpy(script_print_buf, "null");
            break;
        case 1:
            f53a090(script_print_buf, "%d", pl);
            break;
        case 2:
            f53a090(script_print_buf, "%g", (double)pl * 0.00390625);
            break;
        case 4:
            f53a090(script_print_buf, "%g", (double)undef_name.f);
            break;
        case 5: {
            NameRec *o = names[pl];
            if (t & 0x100)
                f53a090(script_print_buf, "/%s", o->name);
            else
                f53a090(script_print_buf, "%s", o->name);
            break;
        }
        case 6:
            strcpy(script_print_buf, (t & 0x100) ? "[ ... ]" : "{ ... }");
            break;
        case 7:
            strcpy(script_print_buf, "<< ... >>");
            break;
        case 8:
            f53a090(script_print_buf, "\"%s\"", undef_name.s);
            break;
        case 9: {
            char *s = lom_sx_find_label(this, t, LOM_SVQ(undef_name));
            strcpy(script_print_buf, s ? s : "???");
            break;
        }
        case 10:
            strcpy(script_print_buf, "[");
            break;
        case 11:
            strcpy(script_print_buf, "]");
            break;
        case 12:
            strcpy(script_print_buf, "{");
            break;
        case 13:
            strcpy(script_print_buf, "}");
            break;
        case 14:
            strcpy(script_print_buf, "<<");
            break;
        case 15:
            strcpy(script_print_buf, ">>");
            break;
        }
        strcat(buf, " : ");
        strcat(buf, script_print_buf);
    }
    lom_boot_mark(buf);
#ifdef _WIN32
    lom_err_code = error_code;
#endif
    script_raise_error_message(buf);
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
    void script_raise_error_message(char *);
    void script_report_current_error();
};
void GameScript::script_report_current_error()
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
        strcpy(script_print_buf, "?");
        switch (t & 0xff) {
        case 0:
            strcpy(script_print_buf, "null");
            break;
        case 1:
            f53a090(script_print_buf, "%d", pl);
            break;
        case 2:
            f53a090(script_print_buf, "%g", (double)pl * 0.00390625);
            break;
        case 4:
            f53a090(script_print_buf, "%g", (double)*(float *)&pl);
            break;
        case 5: {
            int *o = tab[pl];
            if (t & 0x100)
                f53a090(script_print_buf, "/%s", (char *)o[1]);
            else
                f53a090(script_print_buf, "%s", (char *)o[1]);
            break;
        }
        case 6:
            if (t & 0x100)
                strcpy(script_print_buf, "[ ... ]");
            else
                strcpy(script_print_buf, "{ ... }");
            break;
        case 7:
            strcpy(script_print_buf, "<< ... >>");
            break;
        case 8:
            f53a090(script_print_buf, "\"%s\"", pl);
            break;
        case 9: {
            char *s = f4d4310(t, pl);
            if (s)
                strcpy(script_print_buf, s);
            else
                strcpy(script_print_buf, "???");
            break;
        }
        case 10:
            strcpy(script_print_buf, "[");
            break;
        case 11:
            strcpy(script_print_buf, "]");
            break;
        case 12:
            strcpy(script_print_buf, "{");
            break;
        case 13:
            strcpy(script_print_buf, "}");
            break;
        case 14:
            strcpy(script_print_buf, "<<");
            break;
        case 15:
            strcpy(script_print_buf, ">>");
            break;
        }
        strcat(buf, " : ");
        strcat(buf, script_print_buf);
    }
#ifdef __LP64__
    lom_boot_mark(buf);
#endif
    script_raise_error_message(buf);
}
#endif
