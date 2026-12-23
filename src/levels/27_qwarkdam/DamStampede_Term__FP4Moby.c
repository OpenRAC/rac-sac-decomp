/* DamStampede_Term__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the stampede: it does not come back after a checkpoint and its sound stops.
 */

typedef struct StampedeState {
    char pad_00[8];
    unsigned int sound;             /* 0x08 */
} StampedeState;

typedef struct Moby {
    char pad_00[0x58];
    StampedeState *state;           /* 0x58 */
} Moby;

typedef struct StampedeRef {
    Moby *moby;
} StampedeRef;

extern StampedeRef D_L27_0020BB18;
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

void DamStampede_Term__FP4Moby(Moby *self)
{
    StampedeState *state;

    D_L27_0020BB18.moby = 0;
    state = self->state;
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_StopPositionalSound__FUib(state->sound, 0);
    }
}
