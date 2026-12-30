#pragma once
struct G2dPool {
    G2dNode *free;
    G2dNode *unit_modifier_pool_alloc_node();
    void unit_effect_list_free_chain(G2dNode *) __asm__("__ZN4G12L27unit_effect_list_free_chainEP5G12Nd");
};
