/* Level08Fan_Start__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the fan on: sets its speed and plays the start and the running sound.
 */

typedef struct FanState {
    char pad_00[0x34];
    float speed;                    /* 0x34 */
    int sound;                      /* 0x38 */
} FanState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    FanState *state;                /* 0x58 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L22_003C1F80;
extern SOUND_ASSET_HANDLE D_L22_003C1F88;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float distance, unsigned char channel, int flags);

void Level08Fan_Start__FP4Moby(Moby *self)
{
    FanState *state = self->state;

    self->mode = 1;
    state->speed = 0.75f;
    state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003C1F80, 1.0f, 0.75f, 1, 1.0f, 0, 0);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003C1F88, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
