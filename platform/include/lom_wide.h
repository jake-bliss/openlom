#ifndef LOM_WIDE_H
#define LOM_WIDE_H

#include <SDL3/SDL_stdinc.h>
#include <wchar.h>

/* NULL when the text cannot be converted; free with SDL_free. */
static inline wchar_t *lom_wide(const char *text)
{
    return (wchar_t *)SDL_iconv_string("UTF-16LE", "UTF-8", text, SDL_strlen(text) + 1);
}

#endif
