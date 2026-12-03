struct State {
    unsigned char reserved_0[0x10];
    unsigned int field_10;
};

extern void Begin__12PlayAnimTurn(struct State *state);

void Begin__21StaticMidge_Celebrate(struct State *state)
{
    state->field_10 = 0;
    Begin__12PlayAnimTurn(state);
}
