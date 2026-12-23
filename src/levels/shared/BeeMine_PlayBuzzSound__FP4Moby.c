/* BeeMine_PlayBuzzSound__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the mine's buzzing sound, a different one from level three on, and
 * keeps its handle.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct BeeMineState {
    char pad_00[0x58];
    int buzzSound;          /* 0x58 */
    char pad_5C[0x28C];
    unsigned int level;     /* 0x2E8 */
} BeeMineState;

typedef struct Moby {
    char pad_00[0x58];
    BeeMineState *state;    /* 0x58 */
} Moby;

extern SOUND_ASSET_HANDLE g_beemine_soundHandles[];
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);

void BeeMine_PlayBuzzSound__FP4Moby(Moby *self)
{
    BeeMineState *state = self->state;
    int sound = state->level >= 3;

    state->buzzSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
        self, &g_beemine_soundHandles[sound], 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
