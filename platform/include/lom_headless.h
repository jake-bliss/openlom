#ifndef LOM_HEADLESS_H
#define LOM_HEADLESS_H

#include <strings.h>
#include <stdlib.h>

static inline int lom_headless(void)
{
    const char *v = getenv("LOM_T3_HEADLESS");
    if (v && *v && *v != '0') return 1;
    v = getenv("SDL_VIDEO_DRIVER");
    if (!v) v = getenv("SDL_VIDEODRIVER");
    return v && !strcasecmp(v, "dummy");
}

#endif
