struct PairState {
    unsigned char reserved[0xC];
    void *first;
    void *second;
};

extern struct PairState D_0028FD98;

void *func_00193DE0(void *first, void *second)
{
    struct PairState *state = &D_0028FD98;
    void *previous = state->first;

    state->first = first;
    state->second = second;
    return previous;
}
