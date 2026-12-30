#pragma once
struct G7Tab {
    int v[100];   

    void combat_spells_used_clear();
    void combat_spells_used_add(int a1, int a2);
    int combat_spells_used_get(int a1, int a2);
};
