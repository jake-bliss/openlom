#pragma once
struct G8Im {
    G8Ob *graphic_get_imp(int i) __asm__("__ZN8G6ImpArr15graphic_get_impEi");
    int graphic_new_imp(lom_iptr a, void *b) __asm__("__ZN8G6ImpArr15graphic_new_impEll");
};
