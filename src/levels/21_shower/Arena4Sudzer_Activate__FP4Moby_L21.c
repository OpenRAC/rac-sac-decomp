/* Arena4Sudzer_Activate__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the sudzer on and starts its looping sound, unless it is already running
 * or has been smashed.
 */

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

typedef struct SudzerState {
    char pad_00[0x54];
    unsigned int sound;             /* 0x54 */
} SudzerState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    SudzerState *state;             /* 0x58 */
} Moby;

extern SoundHandle D_L21_003CCD98;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound,
    float volume, float pitch, int b, float distance, unsigned char c, int d);

void Arena4Sudzer_Activate__FP4Moby(Moby *self)
{
    if (self->mode != 3 && self->mode != 1) {
        SudzerState *state = self->state;

        self->mode = 1;
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L21_003CCD98, 1.0f,
                                                                             1.0f, 1, 1.0f, 0, 0);
    }
}
