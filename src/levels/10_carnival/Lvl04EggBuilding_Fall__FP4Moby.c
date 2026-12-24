/* Lvl04EggBuilding_Fall__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the fall of the egg building: next mode, one flag cleared, and its sound.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x1E];
    int flags;                      /* 0x64 */
} Moby;

extern SOUND_ASSET_HANDLE D_L10_003B2568[];

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance,
    unsigned char c, int d);

void Lvl04EggBuilding_Fall__FP4Moby(Moby *self)
{
    self->mode = 1;
    self->flags &= ~0x10;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L10_003B2568[0], 1.0f, 1.0f, 1,
                                                          1.0f, 0, 0);
}
