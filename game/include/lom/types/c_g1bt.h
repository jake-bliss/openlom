#pragma once

struct Entity;

struct G1BT {
    int combat_unit_blocked_flags_407d50() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int combat_cone_cell(int, int, int, int *, Entity **) __asm__("__ZN4G1BT16combat_cone_cellEiiiPiS0_");
};
