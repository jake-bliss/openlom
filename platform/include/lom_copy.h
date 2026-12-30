#ifndef LOM_COPY_H
#define LOM_COPY_H

#include <SDL3/SDL.h>
#ifdef SDL_PLATFORM_WINDOWS
/* Not <windows.h>: src/native has a stand-in of that name on some targets' include path. */
#include <windef.h>
#include <winbase.h>
#include <winnls.h>
#endif

static inline void lom_clear_readonly(const char *path)
{
#ifdef SDL_PLATFORM_WINDOWS
    wchar_t wide[1024];
    if (!MultiByteToWideChar(CP_UTF8, 0, path, -1, wide, 1024)) return;
    DWORD a = GetFileAttributesW(wide);
    if (a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_READONLY))
        SetFileAttributesW(wide, a & ~(DWORD)FILE_ATTRIBUTE_READONLY);
#else
    (void)path;
#endif
}

#ifdef SDL_PLATFORM_WINDOWS
/* Not SDL_CopyFile: it passes CopyFileExW a flag Windows XP does not support. */
static inline int lom_copy_file(const char *from, const char *to)
{
    char part[1024], why[256] = "name too long or not UTF-8";
    wchar_t source[1024], wide[1024];
    if ((size_t)SDL_snprintf(part, sizeof part, "%s.lc~", to) < sizeof part &&
        MultiByteToWideChar(CP_UTF8, 0, from, -1, source, 1024) && MultiByteToWideChar(CP_UTF8, 0, part, -1, wide, 1024)) {
        lom_clear_readonly(part);
        if (CopyFileW(source, wide, FALSE)) {
            lom_clear_readonly(part);
            lom_clear_readonly(to);
            if (SDL_RenamePath(part, to)) return 1;
            SDL_snprintf(why, sizeof why, "rename: %s", SDL_GetError());
        } else
            SDL_snprintf(why, sizeof why, "Windows error %lu", (unsigned long)GetLastError());
        lom_clear_readonly(part);
        SDL_RemovePath(part);
    }
    SDL_Log("copy failed: %s to %s, %s", from, to, why);
    SDL_SetError("copy failed, %s", why);
    return 0;
}
#else
static inline int lom_copy_file(const char *from, const char *to)
{
    return SDL_CopyFile(from, to);
}
#endif

#endif
