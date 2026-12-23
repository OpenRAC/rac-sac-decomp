/* SoundEmitter_StartSound__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the emitter's sound, keeps its handle and tells whether it started.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct SoundEmitterState {
    SOUND_ASSET_HANDLE sound;       /* 0x00 */
    unsigned int handle;            /* 0x08 */
} SoundEmitterState;

typedef struct Moby {
    char pad_00[0x58];
    SoundEmitterState *state;       /* 0x58 */
} Moby;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int flag, float distance, unsigned char channel, int force);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);

int SoundEmitter_StartSound__FP4Moby(Moby *moby)
{
    SoundEmitterState *state = moby->state;

    state->handle = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &state->sound, 1.0f, 1.0f, 0, 1.0f, 0, 0);
    return SOUND_IsHandleValid__FUi(state->handle);
}
