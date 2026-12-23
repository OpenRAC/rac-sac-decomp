/* WEAPON_PlayOutOfAmmoSound__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the out-of-ammo sound on the given moby at full volume and normal pitch.
 */

typedef struct Moby Moby;

typedef struct SoundHandle {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SoundHandle;

extern const SoundHandle D_L01_002D7BA0;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SoundHandle *sound, float volume, float pitch, int b,
    float distance, unsigned char c, int d);

void WEAPON_PlayOutOfAmmoSound__FP4Moby(Moby *moby)
{
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_002D7BA0, 1.0f, 1.0f, 1,
                                                          1.0f, 0, 0);
}
