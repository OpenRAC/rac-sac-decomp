/* DamLawnmower_Term__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the three looping sounds of the lawnmower that still play.
 */

typedef struct DamLawnmowerState {
    char pad_00[0x40];
    unsigned int sound_40;      /* 0x40 */
    unsigned int sound_44;      /* 0x44 */
    unsigned int sound_48;      /* 0x48 */
} DamLawnmowerState;

typedef struct Moby {
    char pad_00[0x58];
    DamLawnmowerState *state;   /* 0x58 */
} Moby;

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

void DamLawnmower_Term__FP4Moby(Moby *self)
{
    DamLawnmowerState *state = self->state;

    if (SOUND_IsHandleValid__FUi(state->sound_40)) {
        SOUND_StopPositionalSound__FUib(state->sound_40, 0);
    }
    if (SOUND_IsHandleValid__FUi(state->sound_44)) {
        SOUND_StopPositionalSound__FUib(state->sound_44, 0);
    }
    if (SOUND_IsHandleValid__FUi(state->sound_48)) {
        SOUND_StopPositionalSound__FUib(state->sound_48, 0);
    }
}
