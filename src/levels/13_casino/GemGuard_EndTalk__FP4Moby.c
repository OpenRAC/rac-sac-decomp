/* GemGuard_EndTalk__FP4Moby -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the guard's talk as ended and lets its partner, a casino guard, end his.
 */

typedef struct Moby Moby;

typedef struct GemGuardState {
    char pad_00[0xBC];
    unsigned char talkPhase;    /* 0xBC */
    char pad_BD[7];
    Moby *partner;              /* 0xC4 */
} GemGuardState;

struct Moby {
    char pad_00[0x58];
    GemGuardState *state;       /* 0x58 */
};

extern void CasinoGuard_EndTalk__FP4Moby(Moby *self);

void GemGuard_EndTalk__FP4Moby(Moby *self)
{
    GemGuardState *state = self->state;

    state->talkPhase = 4;
    CasinoGuard_EndTalk__FP4Moby(state->partner);
}
