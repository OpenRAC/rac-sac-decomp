/* CactusPirateBigShot_Init__FP4Moby -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the state of a freshly created shot.
 */

typedef struct ShotState {
    char pad_00[8];
    int unk_08;                     /* 0x08 */
    int unk_0C;                     /* 0x0C */
    float scale;                    /* 0x10 */
} ShotState;

typedef struct Moby {
    char pad_00[0x58];
    ShotState *state;               /* 0x58 */
} Moby;

int CactusPirateBigShot_Init__FP4Moby(Moby *self)
{
    ShotState *state = self->state;

    state->unk_08 = 0;
    state->unk_0C = 0;
    state->scale = 1.0f;
    return 1;
}
