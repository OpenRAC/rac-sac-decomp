/* Level08Fan_Stop__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the fan in its stopping mode and plays the sound for it.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    unsigned char pad_00[0x45];
    unsigned char mode;            /* 0x45 */
} Moby;

extern const SOUND_ASSET_HANDLE D_L22_003C1F90;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float distance, unsigned char group, int loop);

void Level08Fan_Stop__FP4Moby(Moby *self)
{
    self->mode = 4;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003C1F90, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
