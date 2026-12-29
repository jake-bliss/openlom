#ifndef LOM_NETCODE_H
#define LOM_NETCODE_H

#include <string.h>

enum { LOM_CODE_LETTERS = 6, LOM_CODE_SHOWN = 2 * LOM_CODE_LETTERS };

static inline void lom_code_key(char *code, int key)
{
    size_t n = strlen(code);
    if (key >= 'a' && key <= 'z')
        key += 'A' - 'a';
    if (key == '\b' && n) {
        code[n - 1] = 0;
    } else if (key >= 'A' && key <= 'Z' && n < LOM_CODE_LETTERS) {
        code[n] = (char)key;
        code[n + 1] = 0;
    }
}

static inline void lom_code_paste(char *code, const char *text)
{
    const char *from = strrchr(text, ':');
    code[0] = 0;
    for (from = from ? from + 1 : text; *from; from++)
        if (*from != '\b')
            lom_code_key(code, (unsigned char)*from);
}

/* out holds LOM_CODE_SHOWN bytes. */
static inline void lom_code_shown(const char *code, char *out)
{
    for (size_t i = 0; code[i] && i < LOM_CODE_SHOWN - 2; i++) {
        if (i == LOM_CODE_LETTERS / 2)
            *out++ = ' ';
        *out++ = code[i];
    }
    *out = 0;
}

#endif
