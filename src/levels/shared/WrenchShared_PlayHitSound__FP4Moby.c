/* WrenchShared_PlayHitSound__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the wrench hit sound on the given moby at full volume and normal pitch.
 */

typedef struct Moby Moby;

typedef struct SoundHandle {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SoundHandle;

extern const SoundHandle D_L03_003DC2B8;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SoundHandle *sound, float volume, float pitch, int b,
    float distance, unsigned char c, int d);

void WrenchShared_PlayHitSound__FP4Moby(Moby *moby)
{
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L03_003DC2B8, 1.0f, 1.0f, 1,
                                                          1.0f, 0, 0);
}
