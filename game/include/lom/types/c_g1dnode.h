#pragma once

struct G1DNode {
    int id, f4, f8, fc;
    unsigned f10;
    G1DNode *next;
#ifdef __LP64__
    void art_node_run_script(int, int, unsigned, lom_iptr) __asm__("__ZN7G1DNode19art_node_run_scriptEiijPi");
#else
    void art_node_run_script(int, int, int, int);
#endif
};
