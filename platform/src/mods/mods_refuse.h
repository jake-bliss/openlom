#ifndef MODS_REFUSE_H
#define MODS_REFUSE_H

#include <stddef.h>
#include <stdio.h>

/* Writes why something was refused; returns 0 for the caller to return. */
static inline int lom_refuse(char *why, size_t n, const char *what)
{
    snprintf(why, n, "%s", what);
    return 0;
}

#endif
