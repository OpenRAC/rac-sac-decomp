/* Count down the remaining crate-chunk sound interval while active. */
struct ChunkSoundState {
    unsigned char preceding_state[0x310];
    int active;
    int remaining;
};

extern struct ChunkSoundState D_L01_003B19C0;

void CrateChunkController_SoundUpdate__Fv(void)
{
    struct ChunkSoundState *state = &D_L01_003B19C0;
    if (state->active) {
        int next = state->remaining - 1;
        if (next < 1)
            next = 0;
        state->remaining = next;
    }
}
