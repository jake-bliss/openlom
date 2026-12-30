#pragma once

struct G10Pt {
    char *file_build_cd_path(char *tail) __asm__("__ZN5G10Pt18file_build_cd_pathEPKc");
    void *file_open_local_or_cd(const char *name) __asm__("__ZN5G10Op21file_open_local_or_cdEPc");
};
