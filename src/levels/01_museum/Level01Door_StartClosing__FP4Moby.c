/* Level01Door_StartClosing__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the door in its closing phase and plays its sound.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    unsigned char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
} Moby;

extern const SOUND_ASSET_HANDLE D_L01_003AFEF8;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float distance, unsigned char group, int loop);

void Level01Door_StartClosing__FP4Moby(Moby *self)
{
    self->phase = 3;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003AFEF8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
