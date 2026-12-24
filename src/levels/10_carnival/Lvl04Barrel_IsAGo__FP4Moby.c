/* Lvl04Barrel_IsAGo__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the barrel going: it becomes active and its rolling sound starts.
 */

typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

typedef struct BarrelState {
    char pad_00[0x8C];
    int sound;                      /* 0x8C */
} BarrelState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    BarrelState *state;             /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

extern SOUND_ASSET_HANDLE D_L10_003B2550;
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float distance, unsigned char priority, int loop);

void Lvl04Barrel_IsAGo__FP4Moby(Moby *self)
{
    BarrelState *state = self->state;

    self->mode = 1;
    self->flags &= ~0x10;
    state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L10_003B2550, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
