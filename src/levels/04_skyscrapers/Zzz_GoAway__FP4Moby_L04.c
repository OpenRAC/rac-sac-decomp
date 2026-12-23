/* Zzz_GoAway__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the sleep letters of a moby away, the ones that follow it first.
 */

typedef struct Moby Moby;

typedef struct ZzzState {
    char pad_00[0x14];
    Moby *next;                     /* 0x14 */
    char pad_18[0xC];
    unsigned char active;           /* 0x24 */
} ZzzState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    ZzzState *state;                /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
};

void Zzz_GoAway__FP4Moby(Moby *self)
{
    ZzzState *state = self->state;

    if (state->next)
        Zzz_GoAway__FP4Moby(state->next);
    self->mode = 3;
    self->timer = 1.0f;
    state->active = 0;
}
