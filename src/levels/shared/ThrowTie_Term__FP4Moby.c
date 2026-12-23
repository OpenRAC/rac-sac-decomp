/* ThrowTie_Term__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts a thrown tie down: releases its particle groups when it is in one of
 * the two modes that own them, then stops its sound.
 */

typedef struct ThrowTieState {
    int unk_00;                     /* 0x000 */
    char trail[0x1C];               /* 0x004 */
    char burst[0x1AC];              /* 0x020 */
    unsigned int sound;             /* 0x1CC */
    char pad_1D0[0x10];             /* 0x1D0 */
    unsigned char burstActive;      /* 0x1E0 */
} ThrowTieState;

typedef struct Moby {
    char pad_00[0x45];              /* 0x00 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];              /* 0x46 */
    ThrowTieState *state;           /* 0x58 */
} Moby;

extern void PAR_DestroyGroup__FP9PAR_Group(void *g);
extern void MOBY_StopSound__FUi(unsigned int handle);

void ThrowTie_Term__FP4Moby(Moby *moby)
{
    ThrowTieState *state = moby->state;

    if (moby->mode == 2 || moby->mode == 3) {
        PAR_DestroyGroup__FP9PAR_Group(state->trail);
        if (state->burstActive) {
            PAR_DestroyGroup__FP9PAR_Group(state->burst);
        }
    }
    MOBY_StopSound__FUi(state->sound);
}
