#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
#pragma intrinsic(strcpy, strcat)
extern "C" int __cdecl f53a090(char *, const char *, ...);
extern char script_print_buf[];
struct E3Tk {
    char p00[0x80];
#ifdef __LP64__
    char lom_gap_0[96]; NameRec **tab;
#define TXN(b) (tab[b]->name)
#else
    int **tab;
#define TXN(b) (tab[b][1])
#endif
    char *f4d4310(unsigned, int) __asm__("__ZN4G9Sx7f4d4310Eii");
    char *script_value_to_text(unsigned, int, int);
};
#ifdef __LP64__
extern "C" char *lom_sx_find_label(void *sx, int c, long v);
extern "C" char *lom_sx_token_text(void *sx, unsigned a, long b, int c)
{
    if ((a & 0xff) == 8) {
        f53a090(script_print_buf, "\"%s\"", (char *)b);
        return script_print_buf;
    }
    if ((a & 0xff) == 9) {
        char *s = lom_sx_find_label(sx, a, b);
        strcpy(script_print_buf, s ? s : "???");
        if (c != 0)
            strcat(script_print_buf, "(operator)");
        return script_print_buf;
    }
    return ((E3Tk *)sx)->script_value_to_text(a, (int)b, c);
}
#endif
char *E3Tk::script_value_to_text(unsigned a, int b, int c)
{
    const char *s;
    strcpy(script_print_buf, "?");
    switch (a & 0xff) {
    case 0:
        s = "null";
        break;
    case 1:
        f53a090(script_print_buf, "%d", b);
        return script_print_buf;
    case 2:
        f53a090(script_print_buf, "%g", (double)b * 0.00390625);
        return script_print_buf;
    case 4:
        f53a090(script_print_buf, "%g", (double)*(float *)&b);
        return script_print_buf;
    case 5:
        if (c != 0) {
            if (a & 0x100) {
                f53a090(script_print_buf, "/%s (id=%u)", TXN(b), b);
                return script_print_buf;
            }
            f53a090(script_print_buf, "%s (id=%u)", TXN(b), b);
            return script_print_buf;
        }
        if (a & 0x100) {
            f53a090(script_print_buf, "/%s", TXN(b), b);
            return script_print_buf;
        }
        f53a090(script_print_buf, "%s", TXN(b), b);
        return script_print_buf;
    case 6:
        if ((a & 0x100) == 0) {
            strcpy(script_print_buf, "{ ... }");
            return script_print_buf;
        }
        s = "[ ... ]";
        break;
    case 7:
        s = "<< ... >>";
        break;
    case 8:
        f53a090(script_print_buf, "\"%s\"", b);
        return script_print_buf;
    case 9:
        s = f4d4310(a, b);
        if (s == 0)
            strcpy(script_print_buf, "???");
        else
            strcpy(script_print_buf, s);
        if (c == 0)
            return script_print_buf;
        strcat(script_print_buf, "(operator)");
        return script_print_buf;
    case 10:
        strcpy(script_print_buf, "[");
        return script_print_buf;
    case 0xb:
        s = "]";
        break;
    case 0xc:
        strcpy(script_print_buf, "{");
        return script_print_buf;
    case 0xd:
        s = "}";
        break;
    case 0xe:
        strcpy(script_print_buf, "<<");
        return script_print_buf;
    case 0xf:
        s = ">>";
        break;
    default:
        return script_print_buf;
    }
    strcpy(script_print_buf, s);
    return script_print_buf;
}
