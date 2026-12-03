struct State {
    unsigned char reserved_0[0x14];
    unsigned int field_14;
};

extern void Begin__13ArenaPlayAnim(struct State *state);

void Begin__17ReaperBeast_Taunt(struct State *state)
{
    state->field_14 = 0;
    Begin__13ArenaPlayAnim(state);
}
