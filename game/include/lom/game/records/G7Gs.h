struct G7Gs : GameState {
    void script_enum_real_players(GameScript *vm, unsigned tag, lom_svpay payload);
    int combat_spells_used_send();
    int combat_spells_used_apply_packet(char *pkt);
};
