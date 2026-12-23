/* DamSponge_Init__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a sponge at full size and starts its animation at a random frame.
 */

typedef struct SpongeState {
    char pad_00[0x54];
    int unk_54;                     /* 0x54 */
    int pad_58;
    float unk_5C;                   /* 0x5C */
    int pad_60;
    unsigned char unk_64;           /* 0x64 */
} SpongeState;

typedef struct Moby {
    char pad_00[0x58];
    SpongeState *state;             /* 0x58 */
} Moby;

extern void MOBY_SnapMobyAnimRandStart__FP4MobyUi(Moby *moby, unsigned int anim);

int DamSponge_Init__FP4Moby(Moby *self)
{
    SpongeState *state = self->state;

    state->unk_54 = 0;
    state->unk_64 = 1;
    state->unk_5C = 1.0f;
    MOBY_SnapMobyAnimRandStart__FP4MobyUi(self, 0);
    return 1;
}
