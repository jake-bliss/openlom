#pragma once
struct G1DSys {
    G1DImpObj *graphic_get_imp(int) __asm__("__ZN8G6ImpArr15graphic_get_impEi");
    int graphic_new_imp(lom_iptr, void *) __asm__("__ZN8G6ImpArr15graphic_new_impEll");
};
