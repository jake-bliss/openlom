#pragma once

struct G1CArmyC {
    void army_exit_site() __asm__("__ZN8G1CArmyC14army_exit_siteEv");
    void army_teleport(int) __asm__("__ZN8G1CArmyC13army_teleportEi");
};
