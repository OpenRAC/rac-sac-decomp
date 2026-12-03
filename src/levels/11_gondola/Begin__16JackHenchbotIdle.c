struct State {
    unsigned char reserved[0x10];
    unsigned int timer;
};

extern void Begin__15JOAT_Reposition(struct State *state);

void Begin__16JackHenchbotIdle(struct State *state)
{
    state->timer = 0;
    Begin__15JOAT_Reposition(state);
}
