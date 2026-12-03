struct State {
    unsigned char reserved_0[0x1C];
    unsigned int field_1c;
};

extern void Begin__9AlertIdle(struct State *state);

void Begin__27StaticMidge_IdlePersonality(struct State *state)
{
    state->field_1c = 0;
    Begin__9AlertIdle(state);
}
