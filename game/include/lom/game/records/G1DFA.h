struct G1DFA {
    char p[0x4c];
    char lom_gap_0[76]; int cnt;
    char lom_gap_1[4]; char q[0x74];
    char lom_gap_2[108]; G1DSelf s[1];
    G1DNode *army_find_artifact_in_units(int key, int *out);
};
struct G1DTab {
    char p0[8];
    char lom_gap_0[8]; G1DFA **slots;
    char p1[0xc];
    char lom_gap_1[12]; int top;
    char lom_gap_2[4]; char p2[8];
    char lom_gap_3[8]; int first;
    G1DNode *world_find_artifact_in_entities(int key, int *out, int *aux);
    G1DNode *f4298a0(int key, int *out, int *aux);
};
